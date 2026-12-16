      * ==================================================================
      * COPYBOOK : DEPF00ML - EMEA FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF00ML.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(16).
           05  DEPF-STATUS-CODE           PIC X(3).
           05  DEPF-VOYAGE-REF            PIC X(16).
           05  DEPF-QUANTITY              PIC S9(9) COMP.
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-EXPIRY-DATE           PIC 9(8).
           05  DEPF-EXPIRY-DATE-R REDEFINES DEPF-EXPIRY-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-BROKER-REF            PIC X(14).
           05  DEPF-VESSEL-NAME           PIC X(40).
           05  DEPF-CONTACT-EMAIL         PIC X(80).
           05  DEPF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPF-FILLER          PIC X(37).
