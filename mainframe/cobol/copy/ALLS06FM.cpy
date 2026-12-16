      * ==================================================================
      * COPYBOOK : ALLS06FM - AMER1STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS06FM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(10).
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLS-COUNTRY-CODE          PIC X(2).
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLS-SURVEYOR-REF          PIC X(12).
           05  ALLS-LIEN-FLAG             PIC X.
           05  ALLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-CANCELLED-FLAG        PIC X.
           05  ALLS-FILLER          PIC X(26).
