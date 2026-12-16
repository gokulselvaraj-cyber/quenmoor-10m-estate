      * ==================================================================
      * COPYBOOK : DEPP0369 - IBERIA PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP0369.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-CONTACT-EMAIL         PIC X(80).
           05  DEPP-REMARKS               PIC X(120).
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-SURVEYOR-REF          PIC X(12).
           05  DEPP-LINE-COUNT            PIC S9(9) COMP.
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPP-EFFECTIVE-DATE        PIC 9(8).
           05  DEPP-EFFECTIVE-DATE-R REDEFINES DEPP-EFFECTIVE-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-FILLER          PIC X(25).
