      * ==================================================================
      * COPYBOOK : COMH06G6 - AMER1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH06G6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-BROKER-REF            PIC X(14).
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMH-CANCELLED-FLAG        PIC X.
           05  COMH-APPROVED-FLAG         PIC X.
           05  COMH-LINE-COUNT            PIC S9(9) COMP.
           05  COMH-COUNTRY-CODE          PIC X(2).
           05  COMH-LIEN-FLAG             PIC X.
           05  COMH-PRIORITY              PIC S9(9) COMP.
           05  COMH-FILLER          PIC X(22).
