      * ==================================================================
      * COPYBOOK : SETM04ZF - LEVANT MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM04ZF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(10).
           05  SETM-LIEN-FLAG             PIC X.
           05  SETM-APPROVED-FLAG         PIC X.
           05  SETM-REMARKS               PIC X(120).
           05  SETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETM-VESSEL-NAME           PIC X(40).
           05  SETM-PORT-OF-DISCHARGE     PIC X(5).
           05  SETM-BROKER-REF            PIC X(14).
           05  SETM-SETTLEMENT-DATE       PIC 9(8).
           05  SETM-SETTLEMENT-DATE-R REDEFINES SETM-SETTLEMENT-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-TREATY-REF            PIC X(12).
           05  SETM-FILLER          PIC X(19).
