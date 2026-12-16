      * ==================================================================
      * COPYBOOK : CONM00RM - EMEA MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM00RM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-LINE-COUNT            PIC S9(9) COMP.
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-EFFECTIVE-DATE        PIC 9(8).
           05  CONM-EFFECTIVE-DATE-R REDEFINES CONM-EFFECTIVE-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-CONTACT-EMAIL         PIC X(80).
           05  CONM-VESSEL-NAME           PIC X(40).
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-FILLER          PIC X(26).
