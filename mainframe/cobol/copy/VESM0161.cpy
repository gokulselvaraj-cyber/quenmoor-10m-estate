      * ==================================================================
      * COPYBOOK : VESM0161 - APAC MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM0161.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-CANCELLED-FLAG        PIC X.
           05  VESM-COUNTRY-CODE          PIC X(2).
           05  VESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESM-CREATED-TS            PIC X(26).
           05  VESM-TREATY-REF            PIC X(12).
           05  VESM-VESSEL-NAME           PIC X(40).
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-CONTACT-EMAIL         PIC X(80).
           05  VESM-STATUS-CODE           PIC X(3).
           05  VESM-FILLER          PIC X(17).
