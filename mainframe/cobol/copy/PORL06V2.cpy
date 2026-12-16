      * ==================================================================
      * COPYBOOK : PORL06V2 - NORDIC1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL06V2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(10).
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-SURVEYOR-REF          PIC X(12).
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-PORT-OF-DISCHARGE     PIC X(5).
           05  PORL-VOYAGE-REF            PIC X(16).
           05  PORL-REMARKS               PIC X(120).
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-UPDATED-TS            PIC X(26).
           05  PORL-LIEN-FLAG             PIC X.
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-FILLER          PIC X(30).
