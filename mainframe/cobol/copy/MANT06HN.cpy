      * ==================================================================
      * COPYBOOK : MANT06HN - AMER1TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT06HN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-APPROVED-FLAG         PIC X.
           05  MANT-PRIORITY              PIC S9(9) COMP.
           05  MANT-LINE-COUNT            PIC S9(9) COMP.
           05  MANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANT-REMARKS               PIC X(120).
           05  MANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANT-CONTACT-EMAIL         PIC X(80).
           05  MANT-CREATED-BY            PIC X(12).
           05  MANT-FILLER          PIC X(27).
