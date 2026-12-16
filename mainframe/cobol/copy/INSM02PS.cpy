      * ==================================================================
      * COPYBOOK : INSM02PS - NORDIC MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM02PS.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-REMARKS               PIC X(120).
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-FILLER          PIC X(32).
