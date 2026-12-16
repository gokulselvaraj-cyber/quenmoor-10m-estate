      * ==================================================================
      * COPYBOOK : DEPH007L - HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH007L.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(16).
           05  DEPH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPH-REMARKS               PIC X(120).
           05  DEPH-QUANTITY              PIC S9(9) COMP.
           05  DEPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-LIEN-FLAG             PIC X.
           05  DEPH-PERIL-CODE            PIC X(4).
           05  DEPH-CONTACT-EMAIL         PIC X(80).
           05  DEPH-APPROVED-FLAG         PIC X.
           05  DEPH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPH-FILLER          PIC X(25).
