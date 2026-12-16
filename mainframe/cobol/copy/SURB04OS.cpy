      * ==================================================================
      * COPYBOOK : SURB04OS - LEVANT BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB04OS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(16).
           05  SURB-INSURED-NAME          PIC X(60).
           05  SURB-VESSEL-NAME           PIC X(40).
           05  SURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURB-PORT-OF-LOADING       PIC X(5).
           05  SURB-PRIORITY              PIC S9(9) COMP.
           05  SURB-EFFECTIVE-DATE        PIC 9(8).
           05  SURB-EFFECTIVE-DATE-R REDEFINES SURB-EFFECTIVE-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-PORT-OF-DISCHARGE     PIC X(5).
           05  SURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURB-FILLER          PIC X(20).
