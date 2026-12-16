      * ==================================================================
      * COPYBOOK : INVI00K3 - EMEA INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI00K3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(10).
           05  INVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVI-PORT-OF-DISCHARGE     PIC X(5).
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-CREATED-BY            PIC X(12).
           05  INVI-EFFECTIVE-DATE        PIC 9(8).
           05  INVI-EFFECTIVE-DATE-R REDEFINES INVI-EFFECTIVE-DATE.
               10  INVI-YYYY  PIC 9(4).
               10  INVI-MM    PIC 99.
               10  INVI-DD    PIC 99.
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVI-REMARKS               PIC X(120).
           05  INVI-APPROVED-FLAG         PIC X.
           05  INVI-CONTACT-EMAIL         PIC X(80).
           05  INVI-FILLER          PIC X(19).
