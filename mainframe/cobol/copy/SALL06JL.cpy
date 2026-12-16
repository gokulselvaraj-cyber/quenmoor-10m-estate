      * ==================================================================
      * COPYBOOK : SALL06JL - AMER1LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL06JL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(12).
           05  SALL-PORT-OF-LOADING       PIC X(5).
           05  SALL-PRIORITY              PIC S9(9) COMP.
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-CREATED-BY            PIC X(12).
           05  SALL-EFFECTIVE-DATE        PIC 9(8).
           05  SALL-EFFECTIVE-DATE-R REDEFINES SALL-EFFECTIVE-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-LIEN-FLAG             PIC X.
           05  SALL-STATUS-CODE           PIC X(3).
           05  SALL-APPROVED-FLAG         PIC X.
           05  SALL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALL-REMARKS               PIC X(120).
           05  SALL-FILLER          PIC X(25).
