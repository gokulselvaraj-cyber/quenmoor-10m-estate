      * ==================================================================
      * COPYBOOK : ADJF07ME - IBERIA1FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF07ME.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(16).
           05  ADJF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-COUNTRY-CODE          PIC X(2).
           05  ADJF-PORT-OF-LOADING       PIC X(5).
           05  ADJF-CONTACT-EMAIL         PIC X(80).
           05  ADJF-EXPIRY-DATE           PIC 9(8).
           05  ADJF-EXPIRY-DATE-R REDEFINES ADJF-EXPIRY-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-CANCELLED-FLAG        PIC X.
           05  ADJF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJF-FILLER          PIC X(30).
