      * ==================================================================
      * COPYBOOK : ADJF022E - AMER FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF022E.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(16).
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-APPROVED-FLAG         PIC X.
           05  ADJF-LIEN-FLAG             PIC X.
           05  ADJF-BROKER-REF            PIC X(14).
           05  ADJF-CREATED-BY            PIC X(12).
           05  ADJF-CONTACT-EMAIL         PIC X(80).
           05  ADJF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJF-STATUS-CODE           PIC X(3).
           05  ADJF-FILLER          PIC X(30).
