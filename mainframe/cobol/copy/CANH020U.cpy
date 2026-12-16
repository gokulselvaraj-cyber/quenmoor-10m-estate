      * ==================================================================
      * COPYBOOK : CANH020U - AMER HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH020U.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(10).
           05  CANH-BROKER-REF            PIC X(14).
           05  CANH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANH-COUNTRY-CODE          PIC X(2).
           05  CANH-VOYAGE-REF            PIC X(16).
           05  CANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANH-INSURED-NAME          PIC X(60).
           05  CANH-QUANTITY              PIC S9(9) COMP.
           05  CANH-FILLER          PIC X(22).
