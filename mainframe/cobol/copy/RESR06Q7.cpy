      * ==================================================================
      * COPYBOOK : RESR06Q7 - NORDIC1REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR06Q7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(16).
           05  RESR-COUNTRY-CODE          PIC X(2).
           05  RESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESR-EFFECTIVE-DATE        PIC 9(8).
           05  RESR-EFFECTIVE-DATE-R REDEFINES RESR-EFFECTIVE-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-PERIL-CODE            PIC X(4).
           05  RESR-SURVEYOR-REF          PIC X(12).
           05  RESR-CONTACT-EMAIL         PIC X(80).
           05  RESR-PRIORITY              PIC S9(9) COMP.
           05  RESR-TREATY-REF            PIC X(12).
           05  RESR-STATUS-CODE           PIC X(3).
           05  RESR-REMARKS               PIC X(120).
           05  RESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESR-FILLER          PIC X(23).
