      * ==================================================================
      * COPYBOOK : SURS01OG - AMER STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS01OG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-LIEN-FLAG             PIC X.
           05  SURS-CONTACT-EMAIL         PIC X(80).
           05  SURS-PORT-OF-DISCHARGE     PIC X(5).
           05  SURS-TREATY-REF            PIC X(12).
           05  SURS-QUANTITY              PIC S9(9) COMP.
           05  SURS-CURRENCY-CODE         PIC X(3).
           05  SURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-VOYAGE-REF            PIC X(16).
           05  SURS-FILLER          PIC X(32).
