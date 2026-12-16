      * ==================================================================
      * COPYBOOK : WARI06BZ - AMER1INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI06BZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(16).
           05  WARI-UPDATED-TS            PIC X(26).
           05  WARI-SETTLEMENT-DATE       PIC 9(8).
           05  WARI-SETTLEMENT-DATE-R REDEFINES WARI-SETTLEMENT-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-APPROVED-FLAG         PIC X.
           05  WARI-VESSEL-NAME           PIC X(40).
           05  WARI-CURRENCY-CODE         PIC X(3).
           05  WARI-SURVEYOR-REF          PIC X(12).
           05  WARI-EXPIRY-DATE           PIC 9(8).
           05  WARI-EXPIRY-DATE-R REDEFINES WARI-EXPIRY-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-LIEN-FLAG             PIC X.
           05  WARI-STATUS-CODE           PIC X(3).
           05  WARI-INSURED-NAME          PIC X(60).
           05  WARI-FILLER          PIC X(39).
