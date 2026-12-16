      * ==================================================================
      * COPYBOOK : ENDR00P5 - EMEA REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR00P5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(12).
           05  ENDR-COUNTRY-CODE          PIC X(2).
           05  ENDR-CARGO-CLASS           PIC X(4).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-CONTACT-EMAIL         PIC X(80).
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-CURRENCY-CODE         PIC X(3).
           05  ENDR-BROKER-REF            PIC X(14).
           05  ENDR-STATUS-CODE           PIC X(3).
           05  ENDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDR-EFFECTIVE-DATE        PIC 9(8).
           05  ENDR-EFFECTIVE-DATE-R REDEFINES ENDR-EFFECTIVE-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-FILLER          PIC X(33).
