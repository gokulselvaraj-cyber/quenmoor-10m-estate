      * ==================================================================
      * COPYBOOK : ALLI02HY - NORDIC INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI02HY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-CURRENCY-CODE         PIC X(3).
           05  ALLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLI-VESSEL-NAME           PIC X(40).
           05  ALLI-CONTACT-EMAIL         PIC X(80).
           05  ALLI-EXPIRY-DATE           PIC 9(8).
           05  ALLI-EXPIRY-DATE-R REDEFINES ALLI-EXPIRY-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-STATUS-CODE           PIC X(3).
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
