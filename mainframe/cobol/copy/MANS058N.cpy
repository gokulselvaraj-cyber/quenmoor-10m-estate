      * ==================================================================
      * COPYBOOK : MANS058N - EMEA1STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS058N.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(10).
           05  MANS-SETTLEMENT-DATE       PIC 9(8).
           05  MANS-SETTLEMENT-DATE-R REDEFINES MANS-SETTLEMENT-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-REMARKS               PIC X(120).
           05  MANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANS-APPROVED-FLAG         PIC X.
           05  MANS-CONTACT-EMAIL         PIC X(80).
           05  MANS-SURVEYOR-REF          PIC X(12).
           05  MANS-COUNTRY-CODE          PIC X(2).
           05  MANS-LINE-COUNT            PIC S9(9) COMP.
           05  MANS-FILLER          PIC X(39).
