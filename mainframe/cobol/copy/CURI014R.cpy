      * ==================================================================
      * COPYBOOK : CURI014R - APAC INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI014R.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURI-PERIL-CODE            PIC X(4).
           05  CURI-APPROVED-FLAG         PIC X.
           05  CURI-VOYAGE-REF            PIC X(16).
           05  CURI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURI-CURRENCY-CODE         PIC X(3).
           05  CURI-COUNTRY-CODE          PIC X(2).
           05  CURI-STATUS-CODE           PIC X(3).
           05  CURI-LIEN-FLAG             PIC X.
           05  CURI-VESSEL-NAME           PIC X(40).
           05  CURI-EFFECTIVE-DATE        PIC 9(8).
           05  CURI-EFFECTIVE-DATE-R REDEFINES CURI-EFFECTIVE-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-SURVEYOR-REF          PIC X(12).
           05  CURI-FILLER          PIC X(19).
