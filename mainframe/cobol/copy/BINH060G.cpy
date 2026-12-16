      * ==================================================================
      * COPYBOOK : BINH060G - APAC1HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH060G.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(12).
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-COUNTRY-CODE          PIC X(2).
           05  BINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINH-VESSEL-NAME           PIC X(40).
           05  BINH-PORT-OF-DISCHARGE     PIC X(5).
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-PORT-OF-LOADING       PIC X(5).
           05  BINH-CREATED-TS            PIC X(26).
           05  BINH-LIEN-FLAG             PIC X.
           05  BINH-FILLER          PIC X(32).
