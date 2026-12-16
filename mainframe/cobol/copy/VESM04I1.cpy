      * ==================================================================
      * COPYBOOK : VESM04I1 - LEVANT MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM04I1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(16).
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-VESSEL-NAME           PIC X(40).
           05  VESM-EFFECTIVE-DATE        PIC 9(8).
           05  VESM-EFFECTIVE-DATE-R REDEFINES VESM-EFFECTIVE-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESM-PORT-OF-DISCHARGE     PIC X(5).
           05  VESM-STATUS-CODE           PIC X(3).
           05  VESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESM-FILLER          PIC X(17).
