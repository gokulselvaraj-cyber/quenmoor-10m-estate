      * ==================================================================
      * COPYBOOK : SHIH019A - APAC HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH019A.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(16).
           05  SHIH-COUNTRY-CODE          PIC X(2).
           05  SHIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-LIEN-FLAG             PIC X.
           05  SHIH-CURRENCY-CODE         PIC X(3).
           05  SHIH-INSURED-NAME          PIC X(60).
           05  SHIH-APPROVED-FLAG         PIC X.
           05  SHIH-TREATY-REF            PIC X(12).
           05  SHIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIH-FILLER          PIC X(38).
