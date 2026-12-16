      * ==================================================================
      * COPYBOOK : INSF02K3 - NORDIC FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF02K3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-FILLER          PIC X(19).
