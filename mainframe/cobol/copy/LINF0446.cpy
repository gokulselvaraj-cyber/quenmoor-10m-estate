      * ==================================================================
      * COPYBOOK : LINF0446 - BALTIC FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF0446.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(16).
           05  LINF-STATUS-CODE           PIC X(3).
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-SURVEYOR-REF          PIC X(12).
           05  LINF-CONTACT-EMAIL         PIC X(80).
           05  LINF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-CREATED-TS            PIC X(26).
           05  LINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINF-PRIORITY              PIC S9(9) COMP.
           05  LINF-EFFECTIVE-DATE        PIC 9(8).
           05  LINF-EFFECTIVE-DATE-R REDEFINES LINF-EFFECTIVE-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-BROKER-REF            PIC X(14).
           05  LINF-PORT-OF-LOADING       PIC X(5).
           05  LINF-FILLER          PIC X(22).
