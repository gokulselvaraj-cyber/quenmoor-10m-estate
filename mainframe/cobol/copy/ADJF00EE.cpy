      * ==================================================================
      * COPYBOOK : ADJF00EE - FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF00EE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-LIEN-FLAG             PIC X.
           05  ADJF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJF-TREATY-REF            PIC X(12).
           05  ADJF-CONTACT-EMAIL         PIC X(80).
           05  ADJF-CREATED-TS            PIC X(26).
           05  ADJF-VOYAGE-REF            PIC X(16).
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-APPROVED-FLAG         PIC X.
           05  ADJF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJF-FILLER          PIC X(30).
