      * ==================================================================
      * COPYBOOK : CANI0386 - IBERIA INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI0386.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(12).
           05  CANI-SURVEYOR-REF          PIC X(12).
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-COUNTRY-CODE          PIC X(2).
           05  CANI-REMARKS               PIC X(120).
           05  CANI-VOYAGE-REF            PIC X(16).
           05  CANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-PORT-OF-LOADING       PIC X(5).
           05  CANI-FILLER          PIC X(22).
