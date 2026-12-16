      * ==================================================================
      * COPYBOOK : VOYL00UC - EMEA LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL00UC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(10).
           05  VOYL-APPROVED-FLAG         PIC X.
           05  VOYL-REMARKS               PIC X(120).
           05  VOYL-CURRENCY-CODE         PIC X(3).
           05  VOYL-CREATED-BY            PIC X(12).
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYL-COUNTRY-CODE          PIC X(2).
           05  VOYL-TREATY-REF            PIC X(12).
           05  VOYL-PORT-OF-LOADING       PIC X(5).
           05  VOYL-LIEN-FLAG             PIC X.
           05  VOYL-INSURED-NAME          PIC X(60).
           05  VOYL-FILLER          PIC X(28).
