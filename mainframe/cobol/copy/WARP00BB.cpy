      * ==================================================================
      * COPYBOOK : WARP00BB - PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP00BB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(12).
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-CREATED-BY            PIC X(12).
           05  WARP-PRIORITY              PIC S9(9) COMP.
           05  WARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARP-STATUS-CODE           PIC X(3).
           05  WARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARP-COUNTRY-CODE          PIC X(2).
           05  WARP-CONTACT-EMAIL         PIC X(80).
           05  WARP-SETTLEMENT-DATE       PIC 9(8).
           05  WARP-SETTLEMENT-DATE-R REDEFINES WARP-SETTLEMENT-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-QUANTITY              PIC S9(9) COMP.
           05  WARP-VOYAGE-REF            PIC X(16).
           05  WARP-LINE-COUNT            PIC S9(9) COMP.
           05  WARP-FILLER          PIC X(39).
