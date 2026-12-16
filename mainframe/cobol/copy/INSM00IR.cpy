      * ==================================================================
      * COPYBOOK : INSM00IR - MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM00IR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-REMARKS               PIC X(120).
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-FILLER          PIC X(19).
