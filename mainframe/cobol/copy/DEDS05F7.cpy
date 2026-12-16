      * ==================================================================
      * COPYBOOK : DEDS05F7 - EMEA1STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS05F7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-STATUS-CODE           PIC X(3).
           05  DEDS-VOYAGE-REF            PIC X(16).
           05  DEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDS-INSURED-NAME          PIC X(60).
           05  DEDS-LIEN-FLAG             PIC X.
           05  DEDS-UPDATED-TS            PIC X(26).
           05  DEDS-VESSEL-NAME           PIC X(40).
           05  DEDS-PERIL-CODE            PIC X(4).
           05  DEDS-PRIORITY              PIC S9(9) COMP.
           05  DEDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDS-FILLER          PIC X(35).
