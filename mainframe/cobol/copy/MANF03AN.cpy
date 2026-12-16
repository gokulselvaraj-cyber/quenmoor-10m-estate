      * ==================================================================
      * COPYBOOK : MANF03AN - IBERIA FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF03AN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(10).
           05  MANF-PERIL-CODE            PIC X(4).
           05  MANF-EFFECTIVE-DATE        PIC 9(8).
           05  MANF-EFFECTIVE-DATE-R REDEFINES MANF-EFFECTIVE-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANF-PORT-OF-DISCHARGE     PIC X(5).
           05  MANF-CANCELLED-FLAG        PIC X.
           05  MANF-INSURED-NAME          PIC X(60).
           05  MANF-LIEN-FLAG             PIC X.
           05  MANF-CONTACT-EMAIL         PIC X(80).
           05  MANF-PRIORITY              PIC S9(9) COMP.
           05  MANF-QUANTITY              PIC S9(9) COMP.
           05  MANF-VOYAGE-REF            PIC X(16).
           05  MANF-FILLER          PIC X(39).
