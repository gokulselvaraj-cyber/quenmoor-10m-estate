      * ==================================================================
      * COPYBOOK : ENDH021H - AMER HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH021H.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(16).
           05  ENDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDH-EXPIRY-DATE           PIC 9(8).
           05  ENDH-EXPIRY-DATE-R REDEFINES ENDH-EXPIRY-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDH-CREATED-BY            PIC X(12).
           05  ENDH-VOYAGE-REF            PIC X(16).
           05  ENDH-TREATY-REF            PIC X(12).
           05  ENDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDH-QUANTITY              PIC S9(9) COMP.
           05  ENDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDH-PRIORITY              PIC S9(9) COMP.
           05  ENDH-FILLER          PIC X(21).
