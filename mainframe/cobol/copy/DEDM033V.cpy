      * ==================================================================
      * COPYBOOK : DEDM033V - IBERIA MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM033V.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(12).
           05  DEDM-PERIL-CODE            PIC X(4).
           05  DEDM-SURVEYOR-REF          PIC X(12).
           05  DEDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDM-VOYAGE-REF            PIC X(16).
           05  DEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDM-EFFECTIVE-DATE        PIC 9(8).
           05  DEDM-EFFECTIVE-DATE-R REDEFINES DEDM-EFFECTIVE-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-LIEN-FLAG             PIC X.
           05  DEDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDM-VESSEL-NAME           PIC X(40).
           05  DEDM-FILLER          PIC X(35).
