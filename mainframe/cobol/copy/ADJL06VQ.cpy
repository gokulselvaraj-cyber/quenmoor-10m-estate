      * ==================================================================
      * COPYBOOK : ADJL06VQ - NORDIC1LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL06VQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(12).
           05  ADJL-CREATED-TS            PIC X(26).
           05  ADJL-SETTLEMENT-DATE       PIC 9(8).
           05  ADJL-SETTLEMENT-DATE-R REDEFINES ADJL-SETTLEMENT-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-PERIL-CODE            PIC X(4).
           05  ADJL-STATUS-CODE           PIC X(3).
           05  ADJL-PRIORITY              PIC S9(9) COMP.
           05  ADJL-TREATY-REF            PIC X(12).
           05  ADJL-PORT-OF-LOADING       PIC X(5).
           05  ADJL-VESSEL-NAME           PIC X(40).
           05  ADJL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJL-VOYAGE-REF            PIC X(16).
           05  ADJL-CREATED-BY            PIC X(12).
           05  ADJL-INSURED-NAME          PIC X(60).
           05  ADJL-FILLER          PIC X(30).
