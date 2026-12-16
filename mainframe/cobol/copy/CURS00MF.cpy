      * ==================================================================
      * COPYBOOK : CURS00MF - EMEA STORAGE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURS00MF.
           05  CURS-REC-TYPE        PIC X(2).
           05  CURS-CURRENCY-NO           PIC X(12).
           05  CURS-STORAGE-REF           PIC X(12).
           05  CURS-REMARKS               PIC X(120).
           05  CURS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURS-CONTACT-EMAIL         PIC X(80).
           05  CURS-CURRENCY-CODE         PIC X(3).
           05  CURS-COUNTRY-CODE          PIC X(2).
           05  CURS-TREATY-REF            PIC X(12).
           05  CURS-QUANTITY              PIC S9(9) COMP.
           05  CURS-PRIORITY              PIC S9(9) COMP.
           05  CURS-FILLER          PIC X(31).
