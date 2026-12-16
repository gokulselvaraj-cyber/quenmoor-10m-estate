      * ==================================================================
      * COPYBOOK : ALLP06HA - AMER1PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP06HA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(12).
           05  ALLP-SETTLEMENT-DATE       PIC 9(8).
           05  ALLP-SETTLEMENT-DATE-R REDEFINES ALLP-SETTLEMENT-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-VOYAGE-REF            PIC X(16).
           05  ALLP-CREATED-BY            PIC X(12).
           05  ALLP-STATUS-CODE           PIC X(3).
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-EXPIRY-DATE           PIC 9(8).
           05  ALLP-EXPIRY-DATE-R REDEFINES ALLP-EXPIRY-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-FILLER          PIC X(38).
