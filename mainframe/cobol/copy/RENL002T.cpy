      * ==================================================================
      * COPYBOOK : RENL002T - LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL002T.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(12).
           05  RENL-BROKER-REF            PIC X(14).
           05  RENL-COUNTRY-CODE          PIC X(2).
           05  RENL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENL-PRIORITY              PIC S9(9) COMP.
           05  RENL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENL-PORT-OF-LOADING       PIC X(5).
           05  RENL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENL-STATUS-CODE           PIC X(3).
           05  RENL-CURRENCY-CODE         PIC X(3).
           05  RENL-FILLER          PIC X(21).
