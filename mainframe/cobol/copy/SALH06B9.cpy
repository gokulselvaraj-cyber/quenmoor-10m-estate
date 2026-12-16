      * ==================================================================
      * COPYBOOK : SALH06B9 - AMER1HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH06B9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(16).
           05  SALH-APPROVED-FLAG         PIC X.
           05  SALH-COUNTRY-CODE          PIC X(2).
           05  SALH-VESSEL-NAME           PIC X(40).
           05  SALH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALH-LIEN-FLAG             PIC X.
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-EFFECTIVE-DATE        PIC 9(8).
           05  SALH-EFFECTIVE-DATE-R REDEFINES SALH-EFFECTIVE-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-PRIORITY              PIC S9(9) COMP.
           05  SALH-FILLER          PIC X(37).
