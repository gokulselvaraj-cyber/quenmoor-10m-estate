      * ==================================================================
      * COPYBOOK : ACCI05TM - APAC1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI05TM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-TREATY-REF            PIC X(12).
           05  ACCI-LIEN-FLAG             PIC X.
           05  ACCI-PORT-OF-LOADING       PIC X(5).
           05  ACCI-CONTACT-EMAIL         PIC X(80).
           05  ACCI-BROKER-REF            PIC X(14).
           05  ACCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCI-COUNTRY-CODE          PIC X(2).
           05  ACCI-CARGO-CLASS           PIC X(4).
           05  ACCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-SETTLEMENT-DATE       PIC 9(8).
           05  ACCI-SETTLEMENT-DATE-R REDEFINES ACCI-SETTLEMENT-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-PRIORITY              PIC S9(9) COMP.
           05  ACCI-FILLER          PIC X(26).
