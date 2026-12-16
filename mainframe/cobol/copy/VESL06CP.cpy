      * ==================================================================
      * COPYBOOK : VESL06CP - AMER1LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL06CP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(10).
           05  VESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESL-CARGO-CLASS           PIC X(4).
           05  VESL-CONTACT-EMAIL         PIC X(80).
           05  VESL-TREATY-REF            PIC X(12).
           05  VESL-PORT-OF-LOADING       PIC X(5).
           05  VESL-CURRENCY-CODE         PIC X(3).
           05  VESL-APPROVED-FLAG         PIC X.
           05  VESL-REMARKS               PIC X(120).
           05  VESL-FILLER          PIC X(17).
