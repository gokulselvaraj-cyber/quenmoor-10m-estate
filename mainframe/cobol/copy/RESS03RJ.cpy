      * ==================================================================
      * COPYBOOK : RESS03RJ - GULF STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS03RJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(10).
           05  RESS-PORT-OF-LOADING       PIC X(5).
           05  RESS-SURVEYOR-REF          PIC X(12).
           05  RESS-APPROVED-FLAG         PIC X.
           05  RESS-QUANTITY              PIC S9(9) COMP.
           05  RESS-PERIL-CODE            PIC X(4).
           05  RESS-INSURED-NAME          PIC X(60).
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-LINE-COUNT            PIC S9(9) COMP.
           05  RESS-BROKER-REF            PIC X(14).
           05  RESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESS-FILLER          PIC X(23).
