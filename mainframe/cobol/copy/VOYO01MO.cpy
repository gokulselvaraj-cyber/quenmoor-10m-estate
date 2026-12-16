      * ==================================================================
      * COPYBOOK : VOYO01MO - APAC OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO01MO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-TREATY-REF            PIC X(12).
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-LIEN-FLAG             PIC X.
           05  VOYO-QUANTITY              PIC S9(9) COMP.
           05  VOYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYO-APPROVED-FLAG         PIC X.
           05  VOYO-PERIL-CODE            PIC X(4).
           05  VOYO-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYO-FILLER          PIC X(16).
