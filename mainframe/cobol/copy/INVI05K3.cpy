      * ==================================================================
      * COPYBOOK : INVI05K3 - APAC1INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI05K3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVI-CARGO-CLASS           PIC X(4).
           05  INVI-STATUS-CODE           PIC X(3).
           05  INVI-PORT-OF-DISCHARGE     PIC X(5).
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-CONTACT-EMAIL         PIC X(80).
           05  INVI-REMARKS               PIC X(120).
           05  INVI-LIEN-FLAG             PIC X.
           05  INVI-TREATY-REF            PIC X(12).
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-CREATED-BY            PIC X(12).
           05  INVI-EFFECTIVE-DATE        PIC 9(8).
           05  INVI-EFFECTIVE-DATE-R REDEFINES INVI-EFFECTIVE-DATE.
               10  INVI-YYYY  PIC 9(4).
               10  INVI-MM    PIC 99.
               10  INVI-DD    PIC 99.
           05  INVI-FILLER          PIC X(19).
