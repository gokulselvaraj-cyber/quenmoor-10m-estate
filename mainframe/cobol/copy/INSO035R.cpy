      * ==================================================================
      * COPYBOOK : INSO035R - IBERIA OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO035R.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-REMARKS               PIC X(120).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-FILLER          PIC X(31).
