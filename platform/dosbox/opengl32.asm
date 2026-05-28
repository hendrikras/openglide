
opengl32.dll:     file format pei-i386


Disassembly of section .text:

69681000 <.text>:
69681000:	56                   	push   %esi
69681001:	89 c6                	mov    %eax,%esi
69681003:	53                   	push   %ebx
69681004:	83 ec 34             	sub    $0x34,%esp
69681007:	c7 44 24 18 00 00 00 	movl   $0x0,0x18(%esp)
6968100e:	00 
6968100f:	c7 44 24 14 80 00 00 	movl   $0x80,0x14(%esp)
69681016:	00 
69681017:	c7 44 24 10 04 00 00 	movl   $0x4,0x10(%esp)
6968101e:	00 
6968101f:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
69681026:	00 
69681027:	c7 44 24 08 01 00 00 	movl   $0x1,0x8(%esp)
6968102e:	00 
6968102f:	c7 44 24 04 00 00 00 	movl   $0x40000000,0x4(%esp)
69681036:	40 
69681037:	c7 04 24 00 30 68 69 	movl   $0x69683000,(%esp)
6968103e:	ff 15 60 60 68 69    	call   *0x69686060
69681044:	83 ec 1c             	sub    $0x1c,%esp
69681047:	83 f8 ff             	cmp    $0xffffffff,%eax
6968104a:	74 62                	je     0x696810ae
6968104c:	89 c3                	mov    %eax,%ebx
6968104e:	c7 44 24 0c 02 00 00 	movl   $0x2,0xc(%esp)
69681055:	00 
69681056:	c7 44 24 08 00 00 00 	movl   $0x0,0x8(%esp)
6968105d:	00 
6968105e:	c7 44 24 04 00 00 00 	movl   $0x0,0x4(%esp)
69681065:	00 
69681066:	89 04 24             	mov    %eax,(%esp)
69681069:	ff 15 64 60 68 69    	call   *0x69686064
6968106f:	83 ec 10             	sub    $0x10,%esp
69681072:	89 34 24             	mov    %esi,(%esp)
69681075:	ff 15 6c 60 68 69    	call   *0x6968606c
6968107b:	83 ec 04             	sub    $0x4,%esp
6968107e:	8d 54 24 2c          	lea    0x2c(%esp),%edx
69681082:	c7 44 24 10 00 00 00 	movl   $0x0,0x10(%esp)
69681089:	00 
6968108a:	89 54 24 0c          	mov    %edx,0xc(%esp)
6968108e:	89 44 24 08          	mov    %eax,0x8(%esp)
69681092:	89 74 24 04          	mov    %esi,0x4(%esp)
69681096:	89 1c 24             	mov    %ebx,(%esp)
69681099:	ff 15 68 60 68 69    	call   *0x69686068
6968109f:	83 ec 14             	sub    $0x14,%esp
696810a2:	89 1c 24             	mov    %ebx,(%esp)
696810a5:	ff 15 5c 60 68 69    	call   *0x6968605c
696810ab:	83 ec 04             	sub    $0x4,%esp
696810ae:	83 c4 34             	add    $0x34,%esp
696810b1:	5b                   	pop    %ebx
696810b2:	5e                   	pop    %esi
696810b3:	c3                   	ret
696810b4:	8d 74 26 00          	lea    0x0(%esi,%eiz,1),%esi
696810b8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696810bf:	00 
696810c0:	b8 10 30 68 69       	mov    $0x69683010,%eax
696810c5:	83 ec 0c             	sub    $0xc,%esp
696810c8:	e8 33 ff ff ff       	call   0x69681000
696810cd:	a1 00 40 68 69       	mov    0x69684000,%eax
696810d2:	85 c0                	test   %eax,%eax
696810d4:	75 47                	jne    0x6968111d
696810d6:	b8 24 30 68 69       	mov    $0x69683024,%eax
696810db:	e8 20 ff ff ff       	call   0x69681000
696810e0:	ba 01 06 00 00       	mov    $0x601,%edx
696810e5:	b8 ff ff ff ff       	mov    $0xffffffff,%eax
696810ea:	ee                   	out    %al,(%dx)
696810eb:	ec                   	in     (%dx),%al
696810ec:	0f b6 c8             	movzbl %al,%ecx
696810ef:	ec                   	in     (%dx),%al
696810f0:	c1 e0 08             	shl    $0x8,%eax
696810f3:	09 c8                	or     %ecx,%eax
696810f5:	8d 50 ff             	lea    -0x1(%eax),%edx
696810f8:	66 83 fa fd          	cmp    $0xfffd,%dx
696810fc:	77 52                	ja     0x69681150
696810fe:	0f b7 c0             	movzwl %ax,%eax
69681101:	c1 e0 04             	shl    $0x4,%eax
69681104:	a3 08 40 68 69       	mov    %eax,0x69684008
69681109:	b8 81 30 68 69       	mov    $0x69683081,%eax
6968110e:	e8 ed fe ff ff       	call   0x69681000
69681113:	c7 05 00 40 68 69 01 	movl   $0x1,0x69684000
6968111a:	00 00 00 
6968111d:	a1 08 40 68 69       	mov    0x69684008,%eax
69681122:	ba 01 06 00 00       	mov    $0x601,%edx
69681127:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968112d:	83 c0 04             	add    $0x4,%eax
69681130:	a3 04 40 68 69       	mov    %eax,0x69684004
69681135:	31 c0                	xor    %eax,%eax
69681137:	ee                   	out    %al,(%dx)
69681138:	b8 98 30 68 69       	mov    $0x69683098,%eax
6968113d:	e8 be fe ff ff       	call   0x69681000
69681142:	a1 08 40 68 69       	mov    0x69684008,%eax
69681147:	8b 00                	mov    (%eax),%eax
69681149:	83 c4 0c             	add    $0xc,%esp
6968114c:	c2 04 00             	ret    $0x4
6968114f:	90                   	nop
69681150:	b8 44 30 68 69       	mov    $0x69683044,%eax
69681155:	e8 a6 fe ff ff       	call   0x69681000
6968115a:	31 c0                	xor    %eax,%eax
6968115c:	83 c4 0c             	add    $0xc,%esp
6968115f:	c2 04 00             	ret    $0x4
69681162:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
69681168:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968116f:	00 
69681170:	83 ec 0c             	sub    $0xc,%esp
69681173:	b8 b0 30 68 69       	mov    $0x696830b0,%eax
69681178:	e8 83 fe ff ff       	call   0x69681000
6968117d:	a1 08 40 68 69       	mov    0x69684008,%eax
69681182:	8b 54 24 14          	mov    0x14(%esp),%edx
69681186:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968118c:	83 c0 08             	add    $0x8,%eax
6968118f:	89 50 fc             	mov    %edx,-0x4(%eax)
69681192:	ba 01 06 00 00       	mov    $0x601,%edx
69681197:	a3 04 40 68 69       	mov    %eax,0x69684004
6968119c:	b8 01 00 00 00       	mov    $0x1,%eax
696811a1:	ee                   	out    %al,(%dx)
696811a2:	31 c0                	xor    %eax,%eax
696811a4:	83 c4 0c             	add    $0xc,%esp
696811a7:	c2 08 00             	ret    $0x8
696811aa:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
696811b0:	83 ec 0c             	sub    $0xc,%esp
696811b3:	b8 c1 30 68 69       	mov    $0x696830c1,%eax
696811b8:	e8 43 fe ff ff       	call   0x69681000
696811bd:	a1 08 40 68 69       	mov    0x69684008,%eax
696811c2:	8b 54 24 10          	mov    0x10(%esp),%edx
696811c6:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696811cc:	83 c0 08             	add    $0x8,%eax
696811cf:	89 50 fc             	mov    %edx,-0x4(%eax)
696811d2:	ba 01 06 00 00       	mov    $0x601,%edx
696811d7:	a3 04 40 68 69       	mov    %eax,0x69684004
696811dc:	b8 02 00 00 00       	mov    $0x2,%eax
696811e1:	ee                   	out    %al,(%dx)
696811e2:	31 c0                	xor    %eax,%eax
696811e4:	83 c4 0c             	add    $0xc,%esp
696811e7:	c2 04 00             	ret    $0x4
696811ea:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
696811f0:	83 ec 0c             	sub    $0xc,%esp
696811f3:	b8 d4 30 68 69       	mov    $0x696830d4,%eax
696811f8:	e8 03 fe ff ff       	call   0x69681000
696811fd:	a1 08 40 68 69       	mov    0x69684008,%eax
69681202:	ba 01 06 00 00       	mov    $0x601,%edx
69681207:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968120d:	83 c0 04             	add    $0x4,%eax
69681210:	a3 04 40 68 69       	mov    %eax,0x69684004
69681215:	b8 03 00 00 00       	mov    $0x3,%eax
6968121a:	ee                   	out    %al,(%dx)
6968121b:	31 c0                	xor    %eax,%eax
6968121d:	83 c4 0c             	add    $0xc,%esp
69681220:	c2 04 00             	ret    $0x4
69681223:	2e 8d 74 26 00       	lea    %cs:0x0(%esi,%eiz,1),%esi
69681228:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968122f:	00 
69681230:	81 ec 8c 00 00 00    	sub    $0x8c,%esp
69681236:	31 c0                	xor    %eax,%eax
69681238:	8b 8c 24 90 00 00 00 	mov    0x90(%esp),%ecx
6968123f:	85 c9                	test   %ecx,%ecx
69681241:	75 28                	jne    0x6968126b
69681243:	eb 5b                	jmp    0x696812a0
69681245:	eb 19                	jmp    0x69681260
69681247:	90                   	nop
69681248:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968124f:	00 
69681250:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681257:	00 
69681258:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968125f:	00 
69681260:	88 14 04             	mov    %dl,(%esp,%eax,1)
69681263:	83 c0 01             	add    $0x1,%eax
69681266:	83 f8 40             	cmp    $0x40,%eax
69681269:	74 08                	je     0x69681273
6968126b:	0f b6 14 01          	movzbl (%ecx,%eax,1),%edx
6968126f:	84 d2                	test   %dl,%dl
69681271:	75 ed                	jne    0x69681260
69681273:	c6 04 04 00          	movb   $0x0,(%esp,%eax,1)
69681277:	b8 e5 30 68 69       	mov    $0x696830e5,%eax
6968127c:	e8 7f fd ff ff       	call   0x69681000
69681281:	89 e0                	mov    %esp,%eax
69681283:	e8 78 fd ff ff       	call   0x69681000
69681288:	b8 f9 30 68 69       	mov    $0x696830f9,%eax
6968128d:	e8 6e fd ff ff       	call   0x69681000
69681292:	31 c0                	xor    %eax,%eax
69681294:	81 c4 8c 00 00 00    	add    $0x8c,%esp
6968129a:	c2 04 00             	ret    $0x4
6968129d:	8d 76 00             	lea    0x0(%esi),%esi
696812a0:	c6 04 24 00          	movb   $0x0,(%esp)
696812a4:	eb d1                	jmp    0x69681277
696812a6:	66 90                	xchg   %ax,%ax
696812a8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812af:	00 
696812b0:	b8 01 00 00 00       	mov    $0x1,%eax
696812b5:	c2 08 00             	ret    $0x8
696812b8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812bf:	00 
696812c0:	b8 01 00 00 00       	mov    $0x1,%eax
696812c5:	c2 0c 00             	ret    $0xc
696812c8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812cf:	00 
696812d0:	b8 01 00 00 00       	mov    $0x1,%eax
696812d5:	c3                   	ret
696812d6:	66 90                	xchg   %ax,%ax
696812d8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812df:	00 
696812e0:	b8 01 00 00 00       	mov    $0x1,%eax
696812e5:	c3                   	ret
696812e6:	66 90                	xchg   %ax,%ax
696812e8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812ef:	00 
696812f0:	31 c0                	xor    %eax,%eax
696812f2:	c2 10 00             	ret    $0x10
696812f5:	8d 76 00             	lea    0x0(%esi),%esi
696812f8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696812ff:	00 
69681300:	31 c0                	xor    %eax,%eax
69681302:	c2 10 00             	ret    $0x10
69681305:	8d 76 00             	lea    0x0(%esi),%esi
69681308:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968130f:	00 
69681310:	a1 08 40 68 69       	mov    0x69684008,%eax
69681315:	8b 54 24 04          	mov    0x4(%esp),%edx
69681319:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968131f:	83 c0 08             	add    $0x8,%eax
69681322:	89 50 fc             	mov    %edx,-0x4(%eax)
69681325:	ba 01 06 00 00       	mov    $0x601,%edx
6968132a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968132f:	b8 10 00 00 00       	mov    $0x10,%eax
69681334:	ee                   	out    %al,(%dx)
69681335:	c2 04 00             	ret    $0x4
69681338:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968133f:	00 
69681340:	d9 44 24 04          	flds   0x4(%esp)
69681344:	a1 08 40 68 69       	mov    0x69684008,%eax
69681349:	ba 01 06 00 00       	mov    $0x601,%edx
6968134e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681354:	83 c0 14             	add    $0x14,%eax
69681357:	d9 58 f0             	fstps  -0x10(%eax)
6968135a:	d9 44 24 08          	flds   0x8(%esp)
6968135e:	d9 58 f4             	fstps  -0xc(%eax)
69681361:	d9 44 24 0c          	flds   0xc(%esp)
69681365:	d9 58 f8             	fstps  -0x8(%eax)
69681368:	d9 44 24 10          	flds   0x10(%esp)
6968136c:	d9 58 fc             	fstps  -0x4(%eax)
6968136f:	a3 04 40 68 69       	mov    %eax,0x69684004
69681374:	b8 11 00 00 00       	mov    $0x11,%eax
69681379:	ee                   	out    %al,(%dx)
6968137a:	c2 10 00             	ret    $0x10
6968137d:	8d 76 00             	lea    0x0(%esi),%esi
69681380:	dd 44 24 04          	fldl   0x4(%esp)
69681384:	a1 08 40 68 69       	mov    0x69684008,%eax
69681389:	ba 01 06 00 00       	mov    $0x601,%edx
6968138e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681394:	83 c0 0c             	add    $0xc,%eax
69681397:	dd 58 f8             	fstpl  -0x8(%eax)
6968139a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968139f:	b8 12 00 00 00       	mov    $0x12,%eax
696813a4:	ee                   	out    %al,(%dx)
696813a5:	c2 08 00             	ret    $0x8
696813a8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696813af:	00 
696813b0:	a1 08 40 68 69       	mov    0x69684008,%eax
696813b5:	8b 54 24 04          	mov    0x4(%esp),%edx
696813b9:	89 50 04             	mov    %edx,0x4(%eax)
696813bc:	8b 54 24 08          	mov    0x8(%esp),%edx
696813c0:	83 c0 14             	add    $0x14,%eax
696813c3:	c7 40 ec 00 00 00 00 	movl   $0x0,-0x14(%eax)
696813ca:	89 50 f4             	mov    %edx,-0xc(%eax)
696813cd:	8b 54 24 0c          	mov    0xc(%esp),%edx
696813d1:	89 50 f8             	mov    %edx,-0x8(%eax)
696813d4:	8b 54 24 10          	mov    0x10(%esp),%edx
696813d8:	89 50 fc             	mov    %edx,-0x4(%eax)
696813db:	ba 01 06 00 00       	mov    $0x601,%edx
696813e0:	a3 04 40 68 69       	mov    %eax,0x69684004
696813e5:	b8 13 00 00 00       	mov    $0x13,%eax
696813ea:	ee                   	out    %al,(%dx)
696813eb:	c2 10 00             	ret    $0x10
696813ee:	66 90                	xchg   %ax,%ax
696813f0:	a1 08 40 68 69       	mov    0x69684008,%eax
696813f5:	8b 54 24 04          	mov    0x4(%esp),%edx
696813f9:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696813ff:	83 c0 08             	add    $0x8,%eax
69681402:	89 50 fc             	mov    %edx,-0x4(%eax)
69681405:	ba 01 06 00 00       	mov    $0x601,%edx
6968140a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968140f:	b8 14 00 00 00       	mov    $0x14,%eax
69681414:	ee                   	out    %al,(%dx)
69681415:	c2 04 00             	ret    $0x4
69681418:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968141f:	00 
69681420:	a1 08 40 68 69       	mov    0x69684008,%eax
69681425:	8b 54 24 04          	mov    0x4(%esp),%edx
69681429:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968142f:	83 c0 08             	add    $0x8,%eax
69681432:	89 50 fc             	mov    %edx,-0x4(%eax)
69681435:	ba 01 06 00 00       	mov    $0x601,%edx
6968143a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968143f:	b8 15 00 00 00       	mov    $0x15,%eax
69681444:	ee                   	out    %al,(%dx)
69681445:	c2 04 00             	ret    $0x4
69681448:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968144f:	00 
69681450:	a1 08 40 68 69       	mov    0x69684008,%eax
69681455:	8b 54 24 04          	mov    0x4(%esp),%edx
69681459:	89 50 04             	mov    %edx,0x4(%eax)
6968145c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681460:	83 c0 0c             	add    $0xc,%eax
69681463:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
6968146a:	89 50 fc             	mov    %edx,-0x4(%eax)
6968146d:	ba 01 06 00 00       	mov    $0x601,%edx
69681472:	a3 04 40 68 69       	mov    %eax,0x69684004
69681477:	b8 16 00 00 00       	mov    $0x16,%eax
6968147c:	ee                   	out    %al,(%dx)
6968147d:	c2 08 00             	ret    $0x8
69681480:	a1 08 40 68 69       	mov    0x69684008,%eax
69681485:	8b 54 24 04          	mov    0x4(%esp),%edx
69681489:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968148f:	83 c0 08             	add    $0x8,%eax
69681492:	89 50 fc             	mov    %edx,-0x4(%eax)
69681495:	ba 01 06 00 00       	mov    $0x601,%edx
6968149a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968149f:	b8 17 00 00 00       	mov    $0x17,%eax
696814a4:	ee                   	out    %al,(%dx)
696814a5:	c2 04 00             	ret    $0x4
696814a8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696814af:	00 
696814b0:	a1 08 40 68 69       	mov    0x69684008,%eax
696814b5:	0f b6 54 24 04       	movzbl 0x4(%esp),%edx
696814ba:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696814c0:	83 c0 08             	add    $0x8,%eax
696814c3:	89 50 fc             	mov    %edx,-0x4(%eax)
696814c6:	ba 01 06 00 00       	mov    $0x601,%edx
696814cb:	a3 04 40 68 69       	mov    %eax,0x69684004
696814d0:	b8 18 00 00 00       	mov    $0x18,%eax
696814d5:	ee                   	out    %al,(%dx)
696814d6:	c2 04 00             	ret    $0x4
696814d9:	8d b4 26 00 00 00 00 	lea    0x0(%esi,%eiz,1),%esi
696814e0:	d9 44 24 08          	flds   0x8(%esp)
696814e4:	a1 08 40 68 69       	mov    0x69684008,%eax
696814e9:	8b 54 24 04          	mov    0x4(%esp),%edx
696814ed:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696814f3:	83 c0 0c             	add    $0xc,%eax
696814f6:	89 50 f8             	mov    %edx,-0x8(%eax)
696814f9:	ba 01 06 00 00       	mov    $0x601,%edx
696814fe:	d9 58 fc             	fstps  -0x4(%eax)
69681501:	a3 04 40 68 69       	mov    %eax,0x69684004
69681506:	b8 19 00 00 00       	mov    $0x19,%eax
6968150b:	ee                   	out    %al,(%dx)
6968150c:	c2 08 00             	ret    $0x8
6968150f:	90                   	nop
69681510:	a1 08 40 68 69       	mov    0x69684008,%eax
69681515:	8b 54 24 04          	mov    0x4(%esp),%edx
69681519:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968151f:	83 c0 08             	add    $0x8,%eax
69681522:	89 50 fc             	mov    %edx,-0x4(%eax)
69681525:	ba 01 06 00 00       	mov    $0x601,%edx
6968152a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968152f:	b8 1a 00 00 00       	mov    $0x1a,%eax
69681534:	ee                   	out    %al,(%dx)
69681535:	c2 04 00             	ret    $0x4
69681538:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968153f:	00 
69681540:	a1 08 40 68 69       	mov    0x69684008,%eax
69681545:	8b 54 24 04          	mov    0x4(%esp),%edx
69681549:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968154f:	83 c0 08             	add    $0x8,%eax
69681552:	89 50 fc             	mov    %edx,-0x4(%eax)
69681555:	ba 01 06 00 00       	mov    $0x601,%edx
6968155a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968155f:	b8 1b 00 00 00       	mov    $0x1b,%eax
69681564:	ee                   	out    %al,(%dx)
69681565:	c2 04 00             	ret    $0x4
69681568:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968156f:	00 
69681570:	57                   	push   %edi
69681571:	a1 08 40 68 69       	mov    0x69684008,%eax
69681576:	56                   	push   %esi
69681577:	53                   	push   %ebx
69681578:	8b 7c 24 1c          	mov    0x1c(%esp),%edi
6968157c:	83 c0 14             	add    $0x14,%eax
6968157f:	0f b6 4c 24 18       	movzbl 0x18(%esp),%ecx
69681584:	0f b6 5c 24 14       	movzbl 0x14(%esp),%ebx
69681589:	c7 40 ec 00 00 00 00 	movl   $0x0,-0x14(%eax)
69681590:	0f b6 74 24 10       	movzbl 0x10(%esp),%esi
69681595:	89 48 f8             	mov    %ecx,-0x8(%eax)
69681598:	89 f9                	mov    %edi,%ecx
6968159a:	0f b6 d1             	movzbl %cl,%edx
6968159d:	89 70 f0             	mov    %esi,-0x10(%eax)
696815a0:	89 50 fc             	mov    %edx,-0x4(%eax)
696815a3:	ba 01 06 00 00       	mov    $0x601,%edx
696815a8:	89 58 f4             	mov    %ebx,-0xc(%eax)
696815ab:	a3 04 40 68 69       	mov    %eax,0x69684004
696815b0:	b8 1c 00 00 00       	mov    $0x1c,%eax
696815b5:	ee                   	out    %al,(%dx)
696815b6:	5b                   	pop    %ebx
696815b7:	5e                   	pop    %esi
696815b8:	5f                   	pop    %edi
696815b9:	c2 10 00             	ret    $0x10
696815bc:	8d 74 26 00          	lea    0x0(%esi,%eiz,1),%esi
696815c0:	a1 08 40 68 69       	mov    0x69684008,%eax
696815c5:	8b 54 24 04          	mov    0x4(%esp),%edx
696815c9:	89 50 04             	mov    %edx,0x4(%eax)
696815cc:	8b 54 24 08          	mov    0x8(%esp),%edx
696815d0:	83 c0 14             	add    $0x14,%eax
696815d3:	c7 40 ec 00 00 00 00 	movl   $0x0,-0x14(%eax)
696815da:	89 50 f4             	mov    %edx,-0xc(%eax)
696815dd:	8b 54 24 0c          	mov    0xc(%esp),%edx
696815e1:	89 50 f8             	mov    %edx,-0x8(%eax)
696815e4:	8b 54 24 10          	mov    0x10(%esp),%edx
696815e8:	89 50 fc             	mov    %edx,-0x4(%eax)
696815eb:	ba 01 06 00 00       	mov    $0x601,%edx
696815f0:	a3 04 40 68 69       	mov    %eax,0x69684004
696815f5:	b8 1d 00 00 00       	mov    $0x1d,%eax
696815fa:	ee                   	out    %al,(%dx)
696815fb:	c2 10 00             	ret    $0x10
696815fe:	66 90                	xchg   %ax,%ax
69681600:	a1 08 40 68 69       	mov    0x69684008,%eax
69681605:	8b 54 24 04          	mov    0x4(%esp),%edx
69681609:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968160f:	83 c0 08             	add    $0x8,%eax
69681612:	89 50 fc             	mov    %edx,-0x4(%eax)
69681615:	ba 01 06 00 00       	mov    $0x601,%edx
6968161a:	a3 04 40 68 69       	mov    %eax,0x69684004
6968161f:	b8 28 00 00 00       	mov    $0x28,%eax
69681624:	ee                   	out    %al,(%dx)
69681625:	c2 04 00             	ret    $0x4
69681628:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968162f:	00 
69681630:	a1 08 40 68 69       	mov    0x69684008,%eax
69681635:	ba 01 06 00 00       	mov    $0x601,%edx
6968163a:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681640:	83 c0 04             	add    $0x4,%eax
69681643:	a3 04 40 68 69       	mov    %eax,0x69684004
69681648:	b8 29 00 00 00       	mov    $0x29,%eax
6968164d:	ee                   	out    %al,(%dx)
6968164e:	c3                   	ret
6968164f:	90                   	nop
69681650:	a1 08 40 68 69       	mov    0x69684008,%eax
69681655:	ba 01 06 00 00       	mov    $0x601,%edx
6968165a:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681660:	83 c0 04             	add    $0x4,%eax
69681663:	a3 04 40 68 69       	mov    %eax,0x69684004
69681668:	b8 2a 00 00 00       	mov    $0x2a,%eax
6968166d:	ee                   	out    %al,(%dx)
6968166e:	c3                   	ret
6968166f:	90                   	nop
69681670:	a1 08 40 68 69       	mov    0x69684008,%eax
69681675:	ba 01 06 00 00       	mov    $0x601,%edx
6968167a:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681680:	83 c0 04             	add    $0x4,%eax
69681683:	a3 04 40 68 69       	mov    %eax,0x69684004
69681688:	b8 2b 00 00 00       	mov    $0x2b,%eax
6968168d:	ee                   	out    %al,(%dx)
6968168e:	c3                   	ret
6968168f:	90                   	nop
69681690:	dd 44 24 04          	fldl   0x4(%esp)
69681694:	a1 08 40 68 69       	mov    0x69684008,%eax
69681699:	ba 01 06 00 00       	mov    $0x601,%edx
6968169e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696816a4:	83 c0 34             	add    $0x34,%eax
696816a7:	dd 58 d0             	fstpl  -0x30(%eax)
696816aa:	dd 44 24 0c          	fldl   0xc(%esp)
696816ae:	dd 58 d8             	fstpl  -0x28(%eax)
696816b1:	dd 44 24 14          	fldl   0x14(%esp)
696816b5:	dd 58 e0             	fstpl  -0x20(%eax)
696816b8:	dd 44 24 1c          	fldl   0x1c(%esp)
696816bc:	dd 58 e8             	fstpl  -0x18(%eax)
696816bf:	dd 44 24 24          	fldl   0x24(%esp)
696816c3:	dd 58 f0             	fstpl  -0x10(%eax)
696816c6:	dd 44 24 2c          	fldl   0x2c(%esp)
696816ca:	dd 58 f8             	fstpl  -0x8(%eax)
696816cd:	a3 04 40 68 69       	mov    %eax,0x69684004
696816d2:	b8 2c 00 00 00       	mov    $0x2c,%eax
696816d7:	ee                   	out    %al,(%dx)
696816d8:	c2 30 00             	ret    $0x30
696816db:	2e 8d 74 26 00       	lea    %cs:0x0(%esi,%eiz,1),%esi
696816e0:	dd 44 24 04          	fldl   0x4(%esp)
696816e4:	a1 08 40 68 69       	mov    0x69684008,%eax
696816e9:	ba 01 06 00 00       	mov    $0x601,%edx
696816ee:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696816f4:	83 c0 34             	add    $0x34,%eax
696816f7:	dd 58 d0             	fstpl  -0x30(%eax)
696816fa:	dd 44 24 0c          	fldl   0xc(%esp)
696816fe:	dd 58 d8             	fstpl  -0x28(%eax)
69681701:	dd 44 24 14          	fldl   0x14(%esp)
69681705:	dd 58 e0             	fstpl  -0x20(%eax)
69681708:	dd 44 24 1c          	fldl   0x1c(%esp)
6968170c:	dd 58 e8             	fstpl  -0x18(%eax)
6968170f:	dd 44 24 24          	fldl   0x24(%esp)
69681713:	dd 58 f0             	fstpl  -0x10(%eax)
69681716:	dd 44 24 2c          	fldl   0x2c(%esp)
6968171a:	dd 58 f8             	fstpl  -0x8(%eax)
6968171d:	a3 04 40 68 69       	mov    %eax,0x69684004
69681722:	b8 2d 00 00 00       	mov    $0x2d,%eax
69681727:	ee                   	out    %al,(%dx)
69681728:	c2 30 00             	ret    $0x30
6968172b:	2e 8d 74 26 00       	lea    %cs:0x0(%esi,%eiz,1),%esi
69681730:	d9 44 24 04          	flds   0x4(%esp)
69681734:	a1 08 40 68 69       	mov    0x69684008,%eax
69681739:	ba 01 06 00 00       	mov    $0x601,%edx
6968173e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681744:	83 c0 10             	add    $0x10,%eax
69681747:	d9 58 f4             	fstps  -0xc(%eax)
6968174a:	d9 44 24 08          	flds   0x8(%esp)
6968174e:	d9 58 f8             	fstps  -0x8(%eax)
69681751:	d9 44 24 0c          	flds   0xc(%esp)
69681755:	d9 58 fc             	fstps  -0x4(%eax)
69681758:	a3 04 40 68 69       	mov    %eax,0x69684004
6968175d:	b8 2e 00 00 00       	mov    $0x2e,%eax
69681762:	ee                   	out    %al,(%dx)
69681763:	c2 0c 00             	ret    $0xc
69681766:	66 90                	xchg   %ax,%ax
69681768:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968176f:	00 
69681770:	d9 44 24 04          	flds   0x4(%esp)
69681774:	a1 08 40 68 69       	mov    0x69684008,%eax
69681779:	ba 01 06 00 00       	mov    $0x601,%edx
6968177e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681784:	83 c0 14             	add    $0x14,%eax
69681787:	d9 58 f0             	fstps  -0x10(%eax)
6968178a:	d9 44 24 08          	flds   0x8(%esp)
6968178e:	d9 58 f4             	fstps  -0xc(%eax)
69681791:	d9 44 24 0c          	flds   0xc(%esp)
69681795:	d9 58 f8             	fstps  -0x8(%eax)
69681798:	d9 44 24 10          	flds   0x10(%esp)
6968179c:	d9 58 fc             	fstps  -0x4(%eax)
6968179f:	a3 04 40 68 69       	mov    %eax,0x69684004
696817a4:	b8 2f 00 00 00       	mov    $0x2f,%eax
696817a9:	ee                   	out    %al,(%dx)
696817aa:	c2 10 00             	ret    $0x10
696817ad:	8d 76 00             	lea    0x0(%esi),%esi
696817b0:	d9 44 24 04          	flds   0x4(%esp)
696817b4:	a1 08 40 68 69       	mov    0x69684008,%eax
696817b9:	ba 01 06 00 00       	mov    $0x601,%edx
696817be:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696817c4:	83 c0 10             	add    $0x10,%eax
696817c7:	d9 58 f4             	fstps  -0xc(%eax)
696817ca:	d9 44 24 08          	flds   0x8(%esp)
696817ce:	d9 58 f8             	fstps  -0x8(%eax)
696817d1:	d9 44 24 0c          	flds   0xc(%esp)
696817d5:	d9 58 fc             	fstps  -0x4(%eax)
696817d8:	a3 04 40 68 69       	mov    %eax,0x69684004
696817dd:	b8 30 00 00 00       	mov    $0x30,%eax
696817e2:	ee                   	out    %al,(%dx)
696817e3:	c2 0c 00             	ret    $0xc
696817e6:	66 90                	xchg   %ax,%ax
696817e8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696817ef:	00 
696817f0:	8b 15 08 40 68 69    	mov    0x69684008,%edx
696817f6:	8b 4c 24 04          	mov    0x4(%esp),%ecx
696817fa:	31 c0                	xor    %eax,%eax
696817fc:	c7 02 00 00 00 00    	movl   $0x0,(%edx)
69681802:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
69681808:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968180f:	00 
69681810:	d9 04 81             	flds   (%ecx,%eax,4)
69681813:	d9 5c 82 04          	fstps  0x4(%edx,%eax,4)
69681817:	83 c0 01             	add    $0x1,%eax
6968181a:	83 f8 10             	cmp    $0x10,%eax
6968181d:	75 f1                	jne    0x69681810
6968181f:	83 c2 44             	add    $0x44,%edx
69681822:	b8 31 00 00 00       	mov    $0x31,%eax
69681827:	89 15 04 40 68 69    	mov    %edx,0x69684004
6968182d:	ba 01 06 00 00       	mov    $0x601,%edx
69681832:	ee                   	out    %al,(%dx)
69681833:	c2 04 00             	ret    $0x4
69681836:	66 90                	xchg   %ax,%ax
69681838:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968183f:	00 
69681840:	8b 15 08 40 68 69    	mov    0x69684008,%edx
69681846:	8b 4c 24 04          	mov    0x4(%esp),%ecx
6968184a:	31 c0                	xor    %eax,%eax
6968184c:	c7 02 00 00 00 00    	movl   $0x0,(%edx)
69681852:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
69681858:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968185f:	00 
69681860:	d9 04 81             	flds   (%ecx,%eax,4)
69681863:	d9 5c 82 04          	fstps  0x4(%edx,%eax,4)
69681867:	83 c0 01             	add    $0x1,%eax
6968186a:	83 f8 10             	cmp    $0x10,%eax
6968186d:	75 f1                	jne    0x69681860
6968186f:	83 c2 44             	add    $0x44,%edx
69681872:	b8 32 00 00 00       	mov    $0x32,%eax
69681877:	89 15 04 40 68 69    	mov    %edx,0x69684004
6968187d:	ba 01 06 00 00       	mov    $0x601,%edx
69681882:	ee                   	out    %al,(%dx)
69681883:	c2 04 00             	ret    $0x4
69681886:	66 90                	xchg   %ax,%ax
69681888:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968188f:	00 
69681890:	a1 08 40 68 69       	mov    0x69684008,%eax
69681895:	8b 54 24 04          	mov    0x4(%esp),%edx
69681899:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
6968189f:	83 c0 08             	add    $0x8,%eax
696818a2:	89 50 fc             	mov    %edx,-0x4(%eax)
696818a5:	ba 01 06 00 00       	mov    $0x601,%edx
696818aa:	a3 04 40 68 69       	mov    %eax,0x69684004
696818af:	b8 40 00 00 00       	mov    $0x40,%eax
696818b4:	ee                   	out    %al,(%dx)
696818b5:	c2 04 00             	ret    $0x4
696818b8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696818bf:	00 
696818c0:	a1 08 40 68 69       	mov    0x69684008,%eax
696818c5:	ba 01 06 00 00       	mov    $0x601,%edx
696818ca:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696818d0:	83 c0 04             	add    $0x4,%eax
696818d3:	a3 04 40 68 69       	mov    %eax,0x69684004
696818d8:	b8 41 00 00 00       	mov    $0x41,%eax
696818dd:	ee                   	out    %al,(%dx)
696818de:	c3                   	ret
696818df:	90                   	nop
696818e0:	d9 44 24 04          	flds   0x4(%esp)
696818e4:	a1 08 40 68 69       	mov    0x69684008,%eax
696818e9:	ba 01 06 00 00       	mov    $0x601,%edx
696818ee:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696818f4:	83 c0 0c             	add    $0xc,%eax
696818f7:	d9 58 f8             	fstps  -0x8(%eax)
696818fa:	d9 44 24 08          	flds   0x8(%esp)
696818fe:	d9 58 fc             	fstps  -0x4(%eax)
69681901:	a3 04 40 68 69       	mov    %eax,0x69684004
69681906:	b8 42 00 00 00       	mov    $0x42,%eax
6968190b:	ee                   	out    %al,(%dx)
6968190c:	c2 08 00             	ret    $0x8
6968190f:	90                   	nop
69681910:	d9 44 24 04          	flds   0x4(%esp)
69681914:	a1 08 40 68 69       	mov    0x69684008,%eax
69681919:	ba 01 06 00 00       	mov    $0x601,%edx
6968191e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681924:	83 c0 10             	add    $0x10,%eax
69681927:	d9 58 f4             	fstps  -0xc(%eax)
6968192a:	d9 44 24 08          	flds   0x8(%esp)
6968192e:	d9 58 f8             	fstps  -0x8(%eax)
69681931:	d9 44 24 0c          	flds   0xc(%esp)
69681935:	d9 58 fc             	fstps  -0x4(%eax)
69681938:	a3 04 40 68 69       	mov    %eax,0x69684004
6968193d:	b8 43 00 00 00       	mov    $0x43,%eax
69681942:	ee                   	out    %al,(%dx)
69681943:	c2 0c 00             	ret    $0xc
69681946:	66 90                	xchg   %ax,%ax
69681948:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968194f:	00 
69681950:	8b 54 24 04          	mov    0x4(%esp),%edx
69681954:	a1 08 40 68 69       	mov    0x69684008,%eax
69681959:	d9 02                	flds   (%edx)
6968195b:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681961:	83 c0 10             	add    $0x10,%eax
69681964:	d9 58 f4             	fstps  -0xc(%eax)
69681967:	d9 42 04             	flds   0x4(%edx)
6968196a:	d9 58 f8             	fstps  -0x8(%eax)
6968196d:	d9 42 08             	flds   0x8(%edx)
69681970:	ba 01 06 00 00       	mov    $0x601,%edx
69681975:	d9 58 fc             	fstps  -0x4(%eax)
69681978:	a3 04 40 68 69       	mov    %eax,0x69684004
6968197d:	b8 44 00 00 00       	mov    $0x44,%eax
69681982:	ee                   	out    %al,(%dx)
69681983:	c2 04 00             	ret    $0x4
69681986:	66 90                	xchg   %ax,%ax
69681988:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968198f:	00 
69681990:	d9 44 24 04          	flds   0x4(%esp)
69681994:	a1 08 40 68 69       	mov    0x69684008,%eax
69681999:	ba 01 06 00 00       	mov    $0x601,%edx
6968199e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696819a4:	83 c0 0c             	add    $0xc,%eax
696819a7:	d9 58 f8             	fstps  -0x8(%eax)
696819aa:	d9 44 24 08          	flds   0x8(%esp)
696819ae:	d9 58 fc             	fstps  -0x4(%eax)
696819b1:	a3 04 40 68 69       	mov    %eax,0x69684004
696819b6:	b8 45 00 00 00       	mov    $0x45,%eax
696819bb:	ee                   	out    %al,(%dx)
696819bc:	c2 08 00             	ret    $0x8
696819bf:	90                   	nop
696819c0:	8b 54 24 04          	mov    0x4(%esp),%edx
696819c4:	a1 08 40 68 69       	mov    0x69684008,%eax
696819c9:	d9 02                	flds   (%edx)
696819cb:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696819d1:	83 c0 0c             	add    $0xc,%eax
696819d4:	d9 58 f8             	fstps  -0x8(%eax)
696819d7:	d9 42 04             	flds   0x4(%edx)
696819da:	ba 01 06 00 00       	mov    $0x601,%edx
696819df:	d9 58 fc             	fstps  -0x4(%eax)
696819e2:	a3 04 40 68 69       	mov    %eax,0x69684004
696819e7:	b8 46 00 00 00       	mov    $0x46,%eax
696819ec:	ee                   	out    %al,(%dx)
696819ed:	c2 04 00             	ret    $0x4
696819f0:	d9 44 24 04          	flds   0x4(%esp)
696819f4:	a1 08 40 68 69       	mov    0x69684008,%eax
696819f9:	ba 01 06 00 00       	mov    $0x601,%edx
696819fe:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681a04:	83 c0 10             	add    $0x10,%eax
69681a07:	d9 58 f4             	fstps  -0xc(%eax)
69681a0a:	d9 44 24 08          	flds   0x8(%esp)
69681a0e:	d9 58 f8             	fstps  -0x8(%eax)
69681a11:	d9 44 24 0c          	flds   0xc(%esp)
69681a15:	d9 58 fc             	fstps  -0x4(%eax)
69681a18:	a3 04 40 68 69       	mov    %eax,0x69684004
69681a1d:	b8 47 00 00 00       	mov    $0x47,%eax
69681a22:	ee                   	out    %al,(%dx)
69681a23:	c2 0c 00             	ret    $0xc
69681a26:	66 90                	xchg   %ax,%ax
69681a28:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681a2f:	00 
69681a30:	d9 44 24 04          	flds   0x4(%esp)
69681a34:	a1 08 40 68 69       	mov    0x69684008,%eax
69681a39:	ba 01 06 00 00       	mov    $0x601,%edx
69681a3e:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681a44:	83 c0 14             	add    $0x14,%eax
69681a47:	d9 58 f0             	fstps  -0x10(%eax)
69681a4a:	d9 44 24 08          	flds   0x8(%esp)
69681a4e:	d9 58 f4             	fstps  -0xc(%eax)
69681a51:	d9 44 24 0c          	flds   0xc(%esp)
69681a55:	d9 58 f8             	fstps  -0x8(%eax)
69681a58:	d9 44 24 10          	flds   0x10(%esp)
69681a5c:	d9 58 fc             	fstps  -0x4(%eax)
69681a5f:	a3 04 40 68 69       	mov    %eax,0x69684004
69681a64:	b8 48 00 00 00       	mov    $0x48,%eax
69681a69:	ee                   	out    %al,(%dx)
69681a6a:	c2 10 00             	ret    $0x10
69681a6d:	8d 76 00             	lea    0x0(%esi),%esi
69681a70:	a1 08 40 68 69       	mov    0x69684008,%eax
69681a75:	8b 54 24 04          	mov    0x4(%esp),%edx
69681a79:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681a7f:	0f b6 0a             	movzbl (%edx),%ecx
69681a82:	83 c0 10             	add    $0x10,%eax
69681a85:	89 48 f4             	mov    %ecx,-0xc(%eax)
69681a88:	0f b6 4a 01          	movzbl 0x1(%edx),%ecx
69681a8c:	89 48 f8             	mov    %ecx,-0x8(%eax)
69681a8f:	0f b6 52 02          	movzbl 0x2(%edx),%edx
69681a93:	89 50 fc             	mov    %edx,-0x4(%eax)
69681a96:	ba 01 06 00 00       	mov    $0x601,%edx
69681a9b:	a3 04 40 68 69       	mov    %eax,0x69684004
69681aa0:	b8 49 00 00 00       	mov    $0x49,%eax
69681aa5:	ee                   	out    %al,(%dx)
69681aa6:	c2 04 00             	ret    $0x4
69681aa9:	8d b4 26 00 00 00 00 	lea    0x0(%esi,%eiz,1),%esi
69681ab0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ab5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681ab9:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681abf:	0f b6 0a             	movzbl (%edx),%ecx
69681ac2:	83 c0 14             	add    $0x14,%eax
69681ac5:	89 48 f0             	mov    %ecx,-0x10(%eax)
69681ac8:	0f b6 4a 01          	movzbl 0x1(%edx),%ecx
69681acc:	89 48 f4             	mov    %ecx,-0xc(%eax)
69681acf:	0f b6 4a 02          	movzbl 0x2(%edx),%ecx
69681ad3:	89 48 f8             	mov    %ecx,-0x8(%eax)
69681ad6:	0f b6 52 03          	movzbl 0x3(%edx),%edx
69681ada:	89 50 fc             	mov    %edx,-0x4(%eax)
69681add:	ba 01 06 00 00       	mov    $0x601,%edx
69681ae2:	a3 04 40 68 69       	mov    %eax,0x69684004
69681ae7:	b8 4a 00 00 00       	mov    $0x4a,%eax
69681aec:	ee                   	out    %al,(%dx)
69681aed:	c2 04 00             	ret    $0x4
69681af0:	d9 44 24 04          	flds   0x4(%esp)
69681af4:	a1 08 40 68 69       	mov    0x69684008,%eax
69681af9:	ba 01 06 00 00       	mov    $0x601,%edx
69681afe:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681b04:	83 c0 10             	add    $0x10,%eax
69681b07:	d9 58 f4             	fstps  -0xc(%eax)
69681b0a:	d9 44 24 08          	flds   0x8(%esp)
69681b0e:	d9 58 f8             	fstps  -0x8(%eax)
69681b11:	d9 44 24 0c          	flds   0xc(%esp)
69681b15:	d9 58 fc             	fstps  -0x4(%eax)
69681b18:	a3 04 40 68 69       	mov    %eax,0x69684004
69681b1d:	b8 4b 00 00 00       	mov    $0x4b,%eax
69681b22:	ee                   	out    %al,(%dx)
69681b23:	c2 0c 00             	ret    $0xc
69681b26:	66 90                	xchg   %ax,%ax
69681b28:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681b2f:	00 
69681b30:	8b 54 24 04          	mov    0x4(%esp),%edx
69681b34:	a1 08 40 68 69       	mov    0x69684008,%eax
69681b39:	d9 02                	flds   (%edx)
69681b3b:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681b41:	83 c0 10             	add    $0x10,%eax
69681b44:	d9 58 f4             	fstps  -0xc(%eax)
69681b47:	d9 42 04             	flds   0x4(%edx)
69681b4a:	d9 58 f8             	fstps  -0x8(%eax)
69681b4d:	d9 42 08             	flds   0x8(%edx)
69681b50:	ba 01 06 00 00       	mov    $0x601,%edx
69681b55:	d9 58 fc             	fstps  -0x4(%eax)
69681b58:	a3 04 40 68 69       	mov    %eax,0x69684004
69681b5d:	b8 4c 00 00 00       	mov    $0x4c,%eax
69681b62:	ee                   	out    %al,(%dx)
69681b63:	c2 04 00             	ret    $0x4
69681b66:	66 90                	xchg   %ax,%ax
69681b68:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681b6f:	00 
69681b70:	a1 08 40 68 69       	mov    0x69684008,%eax
69681b75:	8b 54 24 04          	mov    0x4(%esp),%edx
69681b79:	89 50 04             	mov    %edx,0x4(%eax)
69681b7c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681b80:	83 c0 0c             	add    $0xc,%eax
69681b83:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681b8a:	89 50 fc             	mov    %edx,-0x4(%eax)
69681b8d:	ba 01 06 00 00       	mov    $0x601,%edx
69681b92:	a3 04 40 68 69       	mov    %eax,0x69684004
69681b97:	b8 60 00 00 00       	mov    $0x60,%eax
69681b9c:	ee                   	out    %al,(%dx)
69681b9d:	c2 08 00             	ret    $0x8
69681ba0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ba5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681ba9:	89 50 04             	mov    %edx,0x4(%eax)
69681bac:	8b 54 24 08          	mov    0x8(%esp),%edx
69681bb0:	83 c0 0c             	add    $0xc,%eax
69681bb3:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681bba:	89 50 fc             	mov    %edx,-0x4(%eax)
69681bbd:	ba 01 06 00 00       	mov    $0x601,%edx
69681bc2:	a3 04 40 68 69       	mov    %eax,0x69684004
69681bc7:	b8 61 00 00 00       	mov    $0x61,%eax
69681bcc:	ee                   	out    %al,(%dx)
69681bcd:	c2 08 00             	ret    $0x8
69681bd0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681bd5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681bd9:	89 50 04             	mov    %edx,0x4(%eax)
69681bdc:	8b 54 24 08          	mov    0x8(%esp),%edx
69681be0:	83 c0 0c             	add    $0xc,%eax
69681be3:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681bea:	89 50 fc             	mov    %edx,-0x4(%eax)
69681bed:	ba 01 06 00 00       	mov    $0x601,%edx
69681bf2:	a3 04 40 68 69       	mov    %eax,0x69684004
69681bf7:	b8 62 00 00 00       	mov    $0x62,%eax
69681bfc:	ee                   	out    %al,(%dx)
69681bfd:	c2 08 00             	ret    $0x8
69681c00:	a1 08 40 68 69       	mov    0x69684008,%eax
69681c05:	8b 54 24 04          	mov    0x4(%esp),%edx
69681c09:	89 50 04             	mov    %edx,0x4(%eax)
69681c0c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681c10:	83 c0 28             	add    $0x28,%eax
69681c13:	c7 40 d8 00 00 00 00 	movl   $0x0,-0x28(%eax)
69681c1a:	89 50 e0             	mov    %edx,-0x20(%eax)
69681c1d:	8b 54 24 0c          	mov    0xc(%esp),%edx
69681c21:	89 50 e4             	mov    %edx,-0x1c(%eax)
69681c24:	8b 54 24 10          	mov    0x10(%esp),%edx
69681c28:	89 50 e8             	mov    %edx,-0x18(%eax)
69681c2b:	8b 54 24 14          	mov    0x14(%esp),%edx
69681c2f:	89 50 ec             	mov    %edx,-0x14(%eax)
69681c32:	8b 54 24 18          	mov    0x18(%esp),%edx
69681c36:	89 50 f0             	mov    %edx,-0x10(%eax)
69681c39:	8b 54 24 1c          	mov    0x1c(%esp),%edx
69681c3d:	89 50 f4             	mov    %edx,-0xc(%eax)
69681c40:	8b 54 24 20          	mov    0x20(%esp),%edx
69681c44:	89 50 f8             	mov    %edx,-0x8(%eax)
69681c47:	8b 54 24 24          	mov    0x24(%esp),%edx
69681c4b:	89 50 fc             	mov    %edx,-0x4(%eax)
69681c4e:	ba 01 06 00 00       	mov    $0x601,%edx
69681c53:	a3 04 40 68 69       	mov    %eax,0x69684004
69681c58:	b8 63 00 00 00       	mov    $0x63,%eax
69681c5d:	ee                   	out    %al,(%dx)
69681c5e:	c2 24 00             	ret    $0x24
69681c61:	8d b4 26 00 00 00 00 	lea    0x0(%esi,%eiz,1),%esi
69681c68:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681c6f:	00 
69681c70:	a1 08 40 68 69       	mov    0x69684008,%eax
69681c75:	8b 54 24 04          	mov    0x4(%esp),%edx
69681c79:	89 50 04             	mov    %edx,0x4(%eax)
69681c7c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681c80:	83 c0 28             	add    $0x28,%eax
69681c83:	c7 40 d8 00 00 00 00 	movl   $0x0,-0x28(%eax)
69681c8a:	89 50 e0             	mov    %edx,-0x20(%eax)
69681c8d:	8b 54 24 0c          	mov    0xc(%esp),%edx
69681c91:	89 50 e4             	mov    %edx,-0x1c(%eax)
69681c94:	8b 54 24 10          	mov    0x10(%esp),%edx
69681c98:	89 50 e8             	mov    %edx,-0x18(%eax)
69681c9b:	8b 54 24 14          	mov    0x14(%esp),%edx
69681c9f:	89 50 ec             	mov    %edx,-0x14(%eax)
69681ca2:	8b 54 24 18          	mov    0x18(%esp),%edx
69681ca6:	89 50 f0             	mov    %edx,-0x10(%eax)
69681ca9:	8b 54 24 1c          	mov    0x1c(%esp),%edx
69681cad:	89 50 f4             	mov    %edx,-0xc(%eax)
69681cb0:	8b 54 24 20          	mov    0x20(%esp),%edx
69681cb4:	89 50 f8             	mov    %edx,-0x8(%eax)
69681cb7:	8b 54 24 24          	mov    0x24(%esp),%edx
69681cbb:	89 50 fc             	mov    %edx,-0x4(%eax)
69681cbe:	ba 01 06 00 00       	mov    $0x601,%edx
69681cc3:	a3 04 40 68 69       	mov    %eax,0x69684004
69681cc8:	b8 64 00 00 00       	mov    $0x64,%eax
69681ccd:	ee                   	out    %al,(%dx)
69681cce:	c2 24 00             	ret    $0x24
69681cd1:	8d b4 26 00 00 00 00 	lea    0x0(%esi,%eiz,1),%esi
69681cd8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681cdf:	00 
69681ce0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ce5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681ce9:	89 50 04             	mov    %edx,0x4(%eax)
69681cec:	8b 54 24 08          	mov    0x8(%esp),%edx
69681cf0:	83 c0 10             	add    $0x10,%eax
69681cf3:	c7 40 f0 00 00 00 00 	movl   $0x0,-0x10(%eax)
69681cfa:	89 50 f8             	mov    %edx,-0x8(%eax)
69681cfd:	8b 54 24 0c          	mov    0xc(%esp),%edx
69681d01:	89 50 fc             	mov    %edx,-0x4(%eax)
69681d04:	ba 01 06 00 00       	mov    $0x601,%edx
69681d09:	a3 04 40 68 69       	mov    %eax,0x69684004
69681d0e:	b8 65 00 00 00       	mov    $0x65,%eax
69681d13:	ee                   	out    %al,(%dx)
69681d14:	c2 0c 00             	ret    $0xc
69681d17:	90                   	nop
69681d18:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681d1f:	00 
69681d20:	a1 08 40 68 69       	mov    0x69684008,%eax
69681d25:	8b 54 24 04          	mov    0x4(%esp),%edx
69681d29:	d9 44 24 0c          	flds   0xc(%esp)
69681d2d:	89 50 04             	mov    %edx,0x4(%eax)
69681d30:	8b 54 24 08          	mov    0x8(%esp),%edx
69681d34:	83 c0 10             	add    $0x10,%eax
69681d37:	c7 40 f0 00 00 00 00 	movl   $0x0,-0x10(%eax)
69681d3e:	89 50 f8             	mov    %edx,-0x8(%eax)
69681d41:	ba 01 06 00 00       	mov    $0x601,%edx
69681d46:	d9 58 fc             	fstps  -0x4(%eax)
69681d49:	a3 04 40 68 69       	mov    %eax,0x69684004
69681d4e:	b8 66 00 00 00       	mov    $0x66,%eax
69681d53:	ee                   	out    %al,(%dx)
69681d54:	c2 0c 00             	ret    $0xc
69681d57:	90                   	nop
69681d58:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681d5f:	00 
69681d60:	a1 08 40 68 69       	mov    0x69684008,%eax
69681d65:	8b 54 24 04          	mov    0x4(%esp),%edx
69681d69:	89 50 04             	mov    %edx,0x4(%eax)
69681d6c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681d70:	83 c0 10             	add    $0x10,%eax
69681d73:	c7 40 f0 00 00 00 00 	movl   $0x0,-0x10(%eax)
69681d7a:	89 50 f8             	mov    %edx,-0x8(%eax)
69681d7d:	8b 54 24 0c          	mov    0xc(%esp),%edx
69681d81:	89 50 fc             	mov    %edx,-0x4(%eax)
69681d84:	ba 01 06 00 00       	mov    $0x601,%edx
69681d89:	a3 04 40 68 69       	mov    %eax,0x69684004
69681d8e:	b8 67 00 00 00       	mov    $0x67,%eax
69681d93:	ee                   	out    %al,(%dx)
69681d94:	c2 0c 00             	ret    $0xc
69681d97:	90                   	nop
69681d98:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681d9f:	00 
69681da0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681da5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681da9:	d9 44 24 0c          	flds   0xc(%esp)
69681dad:	89 50 04             	mov    %edx,0x4(%eax)
69681db0:	8b 54 24 08          	mov    0x8(%esp),%edx
69681db4:	83 c0 10             	add    $0x10,%eax
69681db7:	c7 40 f0 00 00 00 00 	movl   $0x0,-0x10(%eax)
69681dbe:	89 50 f8             	mov    %edx,-0x8(%eax)
69681dc1:	ba 01 06 00 00       	mov    $0x601,%edx
69681dc6:	d9 58 fc             	fstps  -0x4(%eax)
69681dc9:	a3 04 40 68 69       	mov    %eax,0x69684004
69681dce:	b8 68 00 00 00       	mov    $0x68,%eax
69681dd3:	ee                   	out    %al,(%dx)
69681dd4:	c2 0c 00             	ret    $0xc
69681dd7:	90                   	nop
69681dd8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681ddf:	00 
69681de0:	53                   	push   %ebx
69681de1:	ba 01 06 00 00       	mov    $0x601,%edx
69681de6:	83 ec 58             	sub    $0x58,%esp
69681de9:	a1 08 40 68 69       	mov    0x69684008,%eax
69681dee:	8b 4c 24 60          	mov    0x60(%esp),%ecx
69681df2:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681df8:	83 c0 08             	add    $0x8,%eax
69681dfb:	89 48 fc             	mov    %ecx,-0x4(%eax)
69681dfe:	a3 04 40 68 69       	mov    %eax,0x69684004
69681e03:	b8 80 ff ff ff       	mov    $0xffffff80,%eax
69681e08:	ee                   	out    %al,(%dx)
69681e09:	8d 5c 24 10          	lea    0x10(%esp),%ebx
69681e0d:	89 4c 24 08          	mov    %ecx,0x8(%esp)
69681e11:	89 1c 24             	mov    %ebx,(%esp)
69681e14:	c7 44 24 0c 00 00 00 	movl   $0x0,0xc(%esp)
69681e1b:	00 
69681e1c:	c7 44 24 04 fc 30 68 	movl   $0x696830fc,0x4(%esp)
69681e23:	69 
69681e24:	ff 15 74 60 68 69    	call   *0x69686074
69681e2a:	89 d8                	mov    %ebx,%eax
69681e2c:	e8 cf f1 ff ff       	call   0x69681000
69681e31:	83 c4 58             	add    $0x58,%esp
69681e34:	31 c0                	xor    %eax,%eax
69681e36:	5b                   	pop    %ebx
69681e37:	c2 04 00             	ret    $0x4
69681e3a:	8d b6 00 00 00 00    	lea    0x0(%esi),%esi
69681e40:	a1 08 40 68 69       	mov    0x69684008,%eax
69681e45:	8b 54 24 04          	mov    0x4(%esp),%edx
69681e49:	89 50 04             	mov    %edx,0x4(%eax)
69681e4c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681e50:	83 c0 0c             	add    $0xc,%eax
69681e53:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681e5a:	89 50 fc             	mov    %edx,-0x4(%eax)
69681e5d:	ba 01 06 00 00       	mov    $0x601,%edx
69681e62:	a3 04 40 68 69       	mov    %eax,0x69684004
69681e67:	b8 81 ff ff ff       	mov    $0xffffff81,%eax
69681e6c:	ee                   	out    %al,(%dx)
69681e6d:	c2 08 00             	ret    $0x8
69681e70:	a1 08 40 68 69       	mov    0x69684008,%eax
69681e75:	ba 01 06 00 00       	mov    $0x601,%edx
69681e7a:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681e80:	83 c0 04             	add    $0x4,%eax
69681e83:	a3 04 40 68 69       	mov    %eax,0x69684004
69681e88:	b8 82 ff ff ff       	mov    $0xffffff82,%eax
69681e8d:	ee                   	out    %al,(%dx)
69681e8e:	31 c0                	xor    %eax,%eax
69681e90:	c3                   	ret
69681e91:	8d b4 26 00 00 00 00 	lea    0x0(%esi,%eiz,1),%esi
69681e98:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681e9f:	00 
69681ea0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ea5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681ea9:	89 50 04             	mov    %edx,0x4(%eax)
69681eac:	8b 54 24 08          	mov    0x8(%esp),%edx
69681eb0:	83 c0 0c             	add    $0xc,%eax
69681eb3:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681eba:	89 50 fc             	mov    %edx,-0x4(%eax)
69681ebd:	ba 01 06 00 00       	mov    $0x601,%edx
69681ec2:	a3 04 40 68 69       	mov    %eax,0x69684004
69681ec7:	b8 83 ff ff ff       	mov    $0xffffff83,%eax
69681ecc:	ee                   	out    %al,(%dx)
69681ecd:	c2 08 00             	ret    $0x8
69681ed0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ed5:	ba 01 06 00 00       	mov    $0x601,%edx
69681eda:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681ee0:	83 c0 04             	add    $0x4,%eax
69681ee3:	a3 04 40 68 69       	mov    %eax,0x69684004
69681ee8:	b8 90 ff ff ff       	mov    $0xffffff90,%eax
69681eed:	ee                   	out    %al,(%dx)
69681eee:	c3                   	ret
69681eef:	90                   	nop
69681ef0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681ef5:	ba 01 06 00 00       	mov    $0x601,%edx
69681efa:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681f00:	83 c0 04             	add    $0x4,%eax
69681f03:	a3 04 40 68 69       	mov    %eax,0x69684004
69681f08:	b8 91 ff ff ff       	mov    $0xffffff91,%eax
69681f0d:	ee                   	out    %al,(%dx)
69681f0e:	c3                   	ret
69681f0f:	90                   	nop
69681f10:	a1 08 40 68 69       	mov    0x69684008,%eax
69681f15:	8b 54 24 04          	mov    0x4(%esp),%edx
69681f19:	89 50 04             	mov    %edx,0x4(%eax)
69681f1c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681f20:	83 c0 20             	add    $0x20,%eax
69681f23:	c7 40 e0 00 00 00 00 	movl   $0x0,-0x20(%eax)
69681f2a:	89 50 e8             	mov    %edx,-0x18(%eax)
69681f2d:	8b 54 24 0c          	mov    0xc(%esp),%edx
69681f31:	89 50 ec             	mov    %edx,-0x14(%eax)
69681f34:	8b 54 24 10          	mov    0x10(%esp),%edx
69681f38:	89 50 f0             	mov    %edx,-0x10(%eax)
69681f3b:	8b 54 24 14          	mov    0x14(%esp),%edx
69681f3f:	89 50 f4             	mov    %edx,-0xc(%eax)
69681f42:	8b 54 24 18          	mov    0x18(%esp),%edx
69681f46:	89 50 f8             	mov    %edx,-0x8(%eax)
69681f49:	8b 54 24 1c          	mov    0x1c(%esp),%edx
69681f4d:	89 50 fc             	mov    %edx,-0x4(%eax)
69681f50:	ba 01 06 00 00       	mov    $0x601,%edx
69681f55:	a3 04 40 68 69       	mov    %eax,0x69684004
69681f5a:	b8 92 ff ff ff       	mov    $0xffffff92,%eax
69681f5f:	ee                   	out    %al,(%dx)
69681f60:	c2 1c 00             	ret    $0x1c
69681f63:	2e 8d 74 26 00       	lea    %cs:0x0(%esi,%eiz,1),%esi
69681f68:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
69681f6f:	00 
69681f70:	a1 08 40 68 69       	mov    0x69684008,%eax
69681f75:	8b 54 24 04          	mov    0x4(%esp),%edx
69681f79:	89 50 04             	mov    %edx,0x4(%eax)
69681f7c:	8b 54 24 08          	mov    0x8(%esp),%edx
69681f80:	83 c0 0c             	add    $0xc,%eax
69681f83:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681f8a:	89 50 fc             	mov    %edx,-0x4(%eax)
69681f8d:	ba 01 06 00 00       	mov    $0x601,%edx
69681f92:	a3 04 40 68 69       	mov    %eax,0x69684004
69681f97:	b8 93 ff ff ff       	mov    $0xffffff93,%eax
69681f9c:	ee                   	out    %al,(%dx)
69681f9d:	c2 08 00             	ret    $0x8
69681fa0:	d9 44 24 04          	flds   0x4(%esp)
69681fa4:	a1 08 40 68 69       	mov    0x69684008,%eax
69681fa9:	ba 01 06 00 00       	mov    $0x601,%edx
69681fae:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
69681fb4:	83 c0 0c             	add    $0xc,%eax
69681fb7:	d9 58 f8             	fstps  -0x8(%eax)
69681fba:	d9 44 24 08          	flds   0x8(%esp)
69681fbe:	d9 58 fc             	fstps  -0x4(%eax)
69681fc1:	a3 04 40 68 69       	mov    %eax,0x69684004
69681fc6:	b8 94 ff ff ff       	mov    $0xffffff94,%eax
69681fcb:	ee                   	out    %al,(%dx)
69681fcc:	c2 08 00             	ret    $0x8
69681fcf:	90                   	nop
69681fd0:	a1 08 40 68 69       	mov    0x69684008,%eax
69681fd5:	8b 54 24 04          	mov    0x4(%esp),%edx
69681fd9:	89 50 04             	mov    %edx,0x4(%eax)
69681fdc:	8b 54 24 08          	mov    0x8(%esp),%edx
69681fe0:	83 c0 0c             	add    $0xc,%eax
69681fe3:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
69681fea:	89 50 fc             	mov    %edx,-0x4(%eax)
69681fed:	ba 01 06 00 00       	mov    $0x601,%edx
69681ff2:	a3 04 40 68 69       	mov    %eax,0x69684004
69681ff7:	b8 95 ff ff ff       	mov    $0xffffff95,%eax
69681ffc:	ee                   	out    %al,(%dx)
69681ffd:	c2 08 00             	ret    $0x8
69682000:	a1 08 40 68 69       	mov    0x69684008,%eax
69682005:	8b 54 24 04          	mov    0x4(%esp),%edx
69682009:	89 50 04             	mov    %edx,0x4(%eax)
6968200c:	8b 54 24 08          	mov    0x8(%esp),%edx
69682010:	83 c0 0c             	add    $0xc,%eax
69682013:	c7 40 f4 00 00 00 00 	movl   $0x0,-0xc(%eax)
6968201a:	89 50 fc             	mov    %edx,-0x4(%eax)
6968201d:	ba 01 06 00 00       	mov    $0x601,%edx
69682022:	a3 04 40 68 69       	mov    %eax,0x69684004
69682027:	b8 96 ff ff ff       	mov    $0xffffff96,%eax
6968202c:	ee                   	out    %al,(%dx)
6968202d:	c2 08 00             	ret    $0x8
69682030:	b8 01 00 00 00       	mov    $0x1,%eax
69682035:	c2 0c 00             	ret    $0xc
69682038:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968203f:	00 
69682040:	83 ec 0c             	sub    $0xc,%esp
69682043:	b8 19 31 68 69       	mov    $0x69683119,%eax
69682048:	e8 b3 ef ff ff       	call   0x69681000
6968204d:	b8 01 00 00 00       	mov    $0x1,%eax
69682052:	83 c4 0c             	add    $0xc,%esp
69682055:	c2 08 00             	ret    $0x8
69682058:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968205f:	00 
69682060:	83 ec 0c             	sub    $0xc,%esp
69682063:	b8 30 31 68 69       	mov    $0x69683130,%eax
69682068:	e8 93 ef ff ff       	call   0x69681000
6968206d:	b8 01 00 00 00       	mov    $0x1,%eax
69682072:	83 c4 0c             	add    $0xc,%esp
69682075:	c2 0c 00             	ret    $0xc
69682078:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968207f:	00 
69682080:	57                   	push   %edi
69682081:	b8 44 31 68 69       	mov    $0x69683144,%eax
69682086:	53                   	push   %ebx
69682087:	83 ec 04             	sub    $0x4,%esp
6968208a:	8b 5c 24 1c          	mov    0x1c(%esp),%ebx
6968208e:	e8 6d ef ff ff       	call   0x69681000
69682093:	85 db                	test   %ebx,%ebx
69682095:	74 44                	je     0x696820db
69682097:	83 7c 24 18 27       	cmpl   $0x27,0x18(%esp)
6968209c:	76 3d                	jbe    0x696820db
6968209e:	8d 53 06             	lea    0x6(%ebx),%edx
696820a1:	8d 4b 02             	lea    0x2(%ebx),%ecx
696820a4:	31 c0                	xor    %eax,%eax
696820a6:	c7 43 24 00 00 00 00 	movl   $0x0,0x24(%ebx)
696820ad:	83 e2 fc             	and    $0xfffffffc,%edx
696820b0:	29 d1                	sub    %edx,%ecx
696820b2:	89 d7                	mov    %edx,%edi
696820b4:	ba 18 08 00 00       	mov    $0x818,%edx
696820b9:	83 c1 26             	add    $0x26,%ecx
696820bc:	c1 e9 02             	shr    $0x2,%ecx
696820bf:	f3 ab                	rep stos %eax,%es:(%edi)
696820c1:	b8 00 20 00 00       	mov    $0x2000,%eax
696820c6:	c7 03 28 00 01 00    	movl   $0x10028,(%ebx)
696820cc:	c7 43 04 25 00 00 00 	movl   $0x25,0x4(%ebx)
696820d3:	66 89 43 08          	mov    %ax,0x8(%ebx)
696820d7:	66 89 53 17          	mov    %dx,0x17(%ebx)
696820db:	83 c4 04             	add    $0x4,%esp
696820de:	b8 01 00 00 00       	mov    $0x1,%eax
696820e3:	5b                   	pop    %ebx
696820e4:	5f                   	pop    %edi
696820e5:	c2 10 00             	ret    $0x10
696820e8:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
696820ef:	00 
696820f0:	83 ec 0c             	sub    $0xc,%esp
696820f3:	b8 19 31 68 69       	mov    $0x69683119,%eax
696820f8:	e8 03 ef ff ff       	call   0x69681000
696820fd:	b8 01 00 00 00       	mov    $0x1,%eax
69682102:	83 c4 0c             	add    $0xc,%esp
69682105:	c2 08 00             	ret    $0x8
69682108:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968210f:	00 
69682110:	83 ec 0c             	sub    $0xc,%esp
69682113:	b8 30 31 68 69       	mov    $0x69683130,%eax
69682118:	e8 e3 ee ff ff       	call   0x69681000
6968211d:	b8 01 00 00 00       	mov    $0x1,%eax
69682122:	83 c4 0c             	add    $0xc,%esp
69682125:	c2 0c 00             	ret    $0xc
69682128:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968212f:	00 
69682130:	57                   	push   %edi
69682131:	b8 44 31 68 69       	mov    $0x69683144,%eax
69682136:	53                   	push   %ebx
69682137:	83 ec 04             	sub    $0x4,%esp
6968213a:	8b 5c 24 1c          	mov    0x1c(%esp),%ebx
6968213e:	e8 bd ee ff ff       	call   0x69681000
69682143:	85 db                	test   %ebx,%ebx
69682145:	74 44                	je     0x6968218b
69682147:	83 7c 24 18 27       	cmpl   $0x27,0x18(%esp)
6968214c:	76 3d                	jbe    0x6968218b
6968214e:	8d 53 06             	lea    0x6(%ebx),%edx
69682151:	8d 4b 02             	lea    0x2(%ebx),%ecx
69682154:	31 c0                	xor    %eax,%eax
69682156:	c7 43 24 00 00 00 00 	movl   $0x0,0x24(%ebx)
6968215d:	83 e2 fc             	and    $0xfffffffc,%edx
69682160:	29 d1                	sub    %edx,%ecx
69682162:	89 d7                	mov    %edx,%edi
69682164:	ba 18 08 00 00       	mov    $0x818,%edx
69682169:	83 c1 26             	add    $0x26,%ecx
6968216c:	c1 e9 02             	shr    $0x2,%ecx
6968216f:	f3 ab                	rep stos %eax,%es:(%edi)
69682171:	b8 00 20 00 00       	mov    $0x2000,%eax
69682176:	c7 03 28 00 01 00    	movl   $0x10028,(%ebx)
6968217c:	c7 43 04 25 00 00 00 	movl   $0x25,0x4(%ebx)
69682183:	66 89 43 08          	mov    %ax,0x8(%ebx)
69682187:	66 89 53 17          	mov    %dx,0x17(%ebx)
6968218b:	83 c4 04             	add    $0x4,%esp
6968218e:	b8 01 00 00 00       	mov    $0x1,%eax
69682193:	5b                   	pop    %ebx
69682194:	5f                   	pop    %edi
69682195:	c2 10 00             	ret    $0x10
69682198:	2e 8d b4 26 00 00 00 	lea    %cs:0x0(%esi,%eiz,1),%esi
6968219f:	00 
696821a0:	83 ec 0c             	sub    $0xc,%esp
696821a3:	b8 d4 30 68 69       	mov    $0x696830d4,%eax
696821a8:	e8 53 ee ff ff       	call   0x69681000
696821ad:	a1 08 40 68 69       	mov    0x69684008,%eax
696821b2:	ba 01 06 00 00       	mov    $0x601,%edx
696821b7:	c7 00 00 00 00 00    	movl   $0x0,(%eax)
696821bd:	83 c0 04             	add    $0x4,%eax
696821c0:	a3 04 40 68 69       	mov    %eax,0x69684004
696821c5:	b8 03 00 00 00       	mov    $0x3,%eax
696821ca:	ee                   	out    %al,(%dx)
696821cb:	31 c0                	xor    %eax,%eax
696821cd:	83 c4 0c             	add    $0xc,%esp
696821d0:	c2 04 00             	ret    $0x4
696821d3:	90                   	nop
696821d4:	90                   	nop
696821d5:	90                   	nop
696821d6:	90                   	nop
696821d7:	90                   	nop
696821d8:	90                   	nop
696821d9:	90                   	nop
696821da:	90                   	nop
696821db:	90                   	nop
696821dc:	90                   	nop
696821dd:	90                   	nop
696821de:	90                   	nop
696821df:	90                   	nop
