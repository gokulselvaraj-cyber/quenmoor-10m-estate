      * ==================================================================
      * COPYBOOK : RENI039T - IBERIA INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI039T.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(10).
           05  RENI-EXPIRY-DATE           PIC 9(8).
           05  RENI-EXPIRY-DATE-R REDEFINES RENI-EXPIRY-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-VOYAGE-REF            PIC X(16).
           05  RENI-LIEN-FLAG             PIC X.
           05  RENI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENI-CURRENCY-CODE         PIC X(3).
           05  RENI-TREATY-REF            PIC X(12).
           05  RENI-REMARKS               PIC X(120).
           05  RENI-FILLER          PIC X(33).
