      * ==================================================================
      * COPYBOOK : HOLL00WN - EMEA LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL00WN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(10).
           05  HOLL-CANCELLED-FLAG        PIC X.
           05  HOLL-CONTACT-EMAIL         PIC X(80).
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-STATUS-CODE           PIC X(3).
           05  HOLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-FILLER          PIC X(39).
