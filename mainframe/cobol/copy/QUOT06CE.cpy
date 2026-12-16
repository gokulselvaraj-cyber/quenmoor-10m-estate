      * ==================================================================
      * COPYBOOK : QUOT06CE - AMER1TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT06CE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(10).
           05  QUOT-CONTACT-EMAIL         PIC X(80).
           05  QUOT-APPROVED-FLAG         PIC X.
           05  QUOT-EFFECTIVE-DATE        PIC 9(8).
           05  QUOT-EFFECTIVE-DATE-R REDEFINES QUOT-EFFECTIVE-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-BROKER-REF            PIC X(14).
           05  QUOT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOT-VOYAGE-REF            PIC X(16).
           05  QUOT-LINE-COUNT            PIC S9(9) COMP.
           05  QUOT-FILLER          PIC X(30).
