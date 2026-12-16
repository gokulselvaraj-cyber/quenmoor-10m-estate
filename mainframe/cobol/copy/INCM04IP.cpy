      * ==================================================================
      * COPYBOOK : INCM04IP - LEVANT MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM04IP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(16).
           05  INCM-VOYAGE-REF            PIC X(16).
           05  INCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCM-BROKER-REF            PIC X(14).
           05  INCM-COUNTRY-CODE          PIC X(2).
           05  INCM-PRIORITY              PIC S9(9) COMP.
           05  INCM-PORT-OF-DISCHARGE     PIC X(5).
           05  INCM-EFFECTIVE-DATE        PIC 9(8).
           05  INCM-EFFECTIVE-DATE-R REDEFINES INCM-EFFECTIVE-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-QUANTITY              PIC S9(9) COMP.
           05  INCM-CANCELLED-FLAG        PIC X.
           05  INCM-LIEN-FLAG             PIC X.
           05  INCM-FILLER          PIC X(17).
