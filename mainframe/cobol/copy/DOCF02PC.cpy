      * ==================================================================
      * COPYBOOK : DOCF02PC - NORDIC FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF02PC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(12).
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-SETTLEMENT-DATE       PIC 9(8).
           05  DOCF-SETTLEMENT-DATE-R REDEFINES DOCF-SETTLEMENT-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-INSURED-NAME          PIC X(60).
           05  DOCF-STATUS-CODE           PIC X(3).
           05  DOCF-COUNTRY-CODE          PIC X(2).
           05  DOCF-VESSEL-NAME           PIC X(40).
           05  DOCF-EFFECTIVE-DATE        PIC 9(8).
           05  DOCF-EFFECTIVE-DATE-R REDEFINES DOCF-EFFECTIVE-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-PRIORITY              PIC S9(9) COMP.
           05  DOCF-BROKER-REF            PIC X(14).
           05  DOCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-PORT-OF-LOADING       PIC X(5).
           05  DOCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCF-FILLER          PIC X(16).
