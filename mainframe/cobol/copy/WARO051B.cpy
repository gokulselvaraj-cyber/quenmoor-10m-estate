      * ==================================================================
      * COPYBOOK : WARO051B - EMEA1OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO051B.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(12).
           05  WARO-TREATY-REF            PIC X(12).
           05  WARO-EFFECTIVE-DATE        PIC 9(8).
           05  WARO-EFFECTIVE-DATE-R REDEFINES WARO-EFFECTIVE-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-PORT-OF-DISCHARGE     PIC X(5).
           05  WARO-VESSEL-NAME           PIC X(40).
           05  WARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARO-PRIORITY              PIC S9(9) COMP.
           05  WARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARO-LIEN-FLAG             PIC X.
           05  WARO-REMARKS               PIC X(120).
           05  WARO-BROKER-REF            PIC X(14).
           05  WARO-FILLER          PIC X(39).
