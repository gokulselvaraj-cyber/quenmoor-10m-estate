      * ==================================================================
      * COPYBOOK : RENS05JH - EMEA1STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS05JH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(10).
           05  RENS-CONTACT-EMAIL         PIC X(80).
           05  RENS-VESSEL-NAME           PIC X(40).
           05  RENS-REMARKS               PIC X(120).
           05  RENS-SETTLEMENT-DATE       PIC 9(8).
           05  RENS-SETTLEMENT-DATE-R REDEFINES RENS-SETTLEMENT-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENS-SURVEYOR-REF          PIC X(12).
           05  RENS-CURRENCY-CODE         PIC X(3).
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-STATUS-CODE           PIC X(3).
           05  RENS-CREATED-BY            PIC X(12).
           05  RENS-INSURED-NAME          PIC X(60).
           05  RENS-PERIL-CODE            PIC X(4).
           05  RENS-FILLER          PIC X(21).
