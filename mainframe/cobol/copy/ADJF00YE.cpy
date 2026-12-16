      * ==================================================================
      * COPYBOOK : ADJF00YE - EMEA FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF00YE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-BROKER-REF            PIC X(14).
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-COUNTRY-CODE          PIC X(2).
           05  ADJF-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJF-EFFECTIVE-DATE        PIC 9(8).
           05  ADJF-EFFECTIVE-DATE-R REDEFINES ADJF-EFFECTIVE-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-STATUS-CODE           PIC X(3).
           05  ADJF-LIEN-FLAG             PIC X.
           05  ADJF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJF-QUANTITY              PIC S9(9) COMP.
           05  ADJF-FILLER          PIC X(30).
