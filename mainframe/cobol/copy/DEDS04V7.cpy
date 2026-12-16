      * ==================================================================
      * COPYBOOK : DEDS04V7 - LEVANT STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS04V7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(10).
           05  DEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDS-STATUS-CODE           PIC X(3).
           05  DEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDS-LIEN-FLAG             PIC X.
           05  DEDS-CREATED-BY            PIC X(12).
           05  DEDS-VOYAGE-REF            PIC X(16).
           05  DEDS-EFFECTIVE-DATE        PIC 9(8).
           05  DEDS-EFFECTIVE-DATE-R REDEFINES DEDS-EFFECTIVE-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-TREATY-REF            PIC X(12).
           05  DEDS-PORT-OF-LOADING       PIC X(5).
           05  DEDS-EXPIRY-DATE           PIC 9(8).
           05  DEDS-EXPIRY-DATE-R REDEFINES DEDS-EXPIRY-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-PRIORITY              PIC S9(9) COMP.
           05  DEDS-FILLER          PIC X(35).
