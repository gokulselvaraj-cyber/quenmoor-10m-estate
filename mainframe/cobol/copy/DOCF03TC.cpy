      * ==================================================================
      * COPYBOOK : DOCF03TC - GULF FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF03TC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-STATUS-CODE           PIC X(3).
           05  DOCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCF-PERIL-CODE            PIC X(4).
           05  DOCF-APPROVED-FLAG         PIC X.
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-CONTACT-EMAIL         PIC X(80).
           05  DOCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-CREATED-TS            PIC X(26).
           05  DOCF-EFFECTIVE-DATE        PIC 9(8).
           05  DOCF-EFFECTIVE-DATE-R REDEFINES DOCF-EFFECTIVE-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-SURVEYOR-REF          PIC X(12).
           05  DOCF-VOYAGE-REF            PIC X(16).
           05  DOCF-INSURED-NAME          PIC X(60).
           05  DOCF-FILLER          PIC X(16).
