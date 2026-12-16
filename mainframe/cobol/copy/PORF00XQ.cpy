      * ==================================================================
      * COPYBOOK : PORF00XQ - EMEA FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF00XQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORF-APPROVED-FLAG         PIC X.
           05  PORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORF-UPDATED-TS            PIC X(26).
           05  PORF-LINE-COUNT            PIC S9(9) COMP.
           05  PORF-PORT-OF-DISCHARGE     PIC X(5).
           05  PORF-QUANTITY              PIC S9(9) COMP.
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-SURVEYOR-REF          PIC X(12).
           05  PORF-CONTACT-EMAIL         PIC X(80).
           05  PORF-VOYAGE-REF            PIC X(16).
           05  PORF-FILLER          PIC X(30).
