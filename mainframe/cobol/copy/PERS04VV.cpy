      * ==================================================================
      * COPYBOOK : PERS04VV - LEVANT STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS04VV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(12).
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-LIEN-FLAG             PIC X.
           05  PERS-PERIL-CODE            PIC X(4).
           05  PERS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERS-BROKER-REF            PIC X(14).
           05  PERS-SETTLEMENT-DATE       PIC 9(8).
           05  PERS-SETTLEMENT-DATE-R REDEFINES PERS-SETTLEMENT-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-PRIORITY              PIC S9(9) COMP.
           05  PERS-REMARKS               PIC X(120).
           05  PERS-CURRENCY-CODE         PIC X(3).
           05  PERS-FILLER          PIC X(35).
