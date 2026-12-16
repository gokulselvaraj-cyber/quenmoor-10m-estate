      * ==================================================================
      * COPYBOOK : MANM069B - AMER1MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM069B.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(12).
           05  MANM-PORT-OF-LOADING       PIC X(5).
           05  MANM-SURVEYOR-REF          PIC X(12).
           05  MANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANM-STATUS-CODE           PIC X(3).
           05  MANM-CURRENCY-CODE         PIC X(3).
           05  MANM-VOYAGE-REF            PIC X(16).
           05  MANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANM-TREATY-REF            PIC X(12).
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-INSURED-NAME          PIC X(60).
           05  MANM-FILLER          PIC X(39).
