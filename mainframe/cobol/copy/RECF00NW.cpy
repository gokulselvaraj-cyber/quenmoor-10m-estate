      * ==================================================================
      * COPYBOOK : RECF00NW - EMEA FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF00NW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
