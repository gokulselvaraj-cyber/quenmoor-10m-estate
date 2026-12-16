      * ==================================================================
      * COPYBOOK : ADJF04UE - LEVANT FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF04UE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-REMARKS               PIC X(120).
           05  ADJF-CREATED-BY            PIC X(12).
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJF-CARGO-CLASS           PIC X(4).
           05  ADJF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJF-APPROVED-FLAG         PIC X.
           05  ADJF-STATUS-CODE           PIC X(3).
           05  ADJF-QUANTITY              PIC S9(9) COMP.
           05  ADJF-LIEN-FLAG             PIC X.
           05  ADJF-FILLER          PIC X(30).
