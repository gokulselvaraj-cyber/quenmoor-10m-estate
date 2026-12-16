      * ==================================================================
      * COPYBOOK : EXCS0533 - EMEA1STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS0533.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-CURRENCY-CODE         PIC X(3).
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-FILLER          PIC X(31).
