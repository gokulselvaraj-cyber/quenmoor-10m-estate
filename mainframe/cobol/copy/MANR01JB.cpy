      * ==================================================================
      * COPYBOOK : MANR01JB - APAC REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR01JB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(16).
           05  MANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANR-LIEN-FLAG             PIC X.
           05  MANR-INSURED-NAME          PIC X(60).
           05  MANR-PRIORITY              PIC S9(9) COMP.
           05  MANR-CONTACT-EMAIL         PIC X(80).
           05  MANR-SURVEYOR-REF          PIC X(12).
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-FILLER          PIC X(39).
