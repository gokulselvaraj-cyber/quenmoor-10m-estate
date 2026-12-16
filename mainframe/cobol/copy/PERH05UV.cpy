      * ==================================================================
      * COPYBOOK : PERH05UV - APAC1HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH05UV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(16).
           05  PERH-INSURED-NAME          PIC X(60).
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-PORT-OF-DISCHARGE     PIC X(5).
           05  PERH-STATUS-CODE           PIC X(3).
           05  PERH-APPROVED-FLAG         PIC X.
           05  PERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERH-LIEN-FLAG             PIC X.
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-TREATY-REF            PIC X(12).
           05  PERH-COUNTRY-CODE          PIC X(2).
           05  PERH-FILLER          PIC X(23).
