      * ==================================================================
      * COPYBOOK : INSI014F - APAC INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI014F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-PRIORITY              PIC S9(9) COMP.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-FILLER          PIC X(31).
