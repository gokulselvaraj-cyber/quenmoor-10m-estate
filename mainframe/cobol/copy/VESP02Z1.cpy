      * ==================================================================
      * COPYBOOK : VESP02Z1 - IBERIA PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP02Z1.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(16).
           05  VESP-COUNTRY-CODE          PIC X(2).
           05  VESP-UPDATED-TS            PIC X(26).
           05  VESP-REMARKS               PIC X(120).
           05  VESP-SURVEYOR-REF          PIC X(12).
           05  VESP-CREATED-BY            PIC X(12).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-TREATY-REF            PIC X(12).
           05  VESP-CARGO-CLASS           PIC X(4).
           05  VESP-CONTACT-EMAIL         PIC X(80).
           05  VESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESP-APPROVED-FLAG         PIC X.
           05  VESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESP-FILLER          PIC X(29).
