      * ==================================================================
      * COPYBOOK : EXCL045P - BALTIC LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL045P.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-COUNTRY-CODE          PIC X(2).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-FILLER          PIC X(29).
