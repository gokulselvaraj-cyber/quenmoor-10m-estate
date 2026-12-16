      * ==================================================================
      * COPYBOOK : CURS016F - APAC STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS016F.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(12).
           05  CURS-CREATED-BY            PIC X(12).
           05  CURS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURS-CONTACT-EMAIL         PIC X(80).
           05  CURS-SURVEYOR-REF          PIC X(12).
           05  CURS-VOYAGE-REF            PIC X(16).
           05  CURS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURS-INSURED-NAME          PIC X(60).
           05  CURS-FILLER          PIC X(31).
