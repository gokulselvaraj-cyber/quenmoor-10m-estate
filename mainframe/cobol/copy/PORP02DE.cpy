      * ==================================================================
      * COPYBOOK : PORP02DE - NORDIC PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP02DE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(12).
           05  PORP-VOYAGE-REF            PIC X(16).
           05  PORP-CONTACT-EMAIL         PIC X(80).
           05  PORP-SURVEYOR-REF          PIC X(12).
           05  PORP-CANCELLED-FLAG        PIC X.
           05  PORP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORP-LIEN-FLAG             PIC X.
           05  PORP-SETTLEMENT-DATE       PIC 9(8).
           05  PORP-SETTLEMENT-DATE-R REDEFINES PORP-SETTLEMENT-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORP-FILLER          PIC X(18).
