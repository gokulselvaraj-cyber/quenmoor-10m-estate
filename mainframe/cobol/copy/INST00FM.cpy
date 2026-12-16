      * ==================================================================
      * COPYBOOK : INST00FM - TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST00FM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-BROKER-REF            PIC X(14).
           05  INST-CREATED-TS            PIC X(26).
           05  INST-LINE-COUNT            PIC S9(9) COMP.
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-LIEN-FLAG             PIC X.
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-FILLER          PIC X(26).
