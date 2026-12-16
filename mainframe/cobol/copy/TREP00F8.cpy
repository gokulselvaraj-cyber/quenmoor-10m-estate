      * ==================================================================
      * COPYBOOK : TREP00F8 - PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP00F8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(12).
           05  TREP-REMARKS               PIC X(120).
           05  TREP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREP-VESSEL-NAME           PIC X(40).
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREP-QUANTITY              PIC S9(9) COMP.
           05  TREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREP-LIEN-FLAG             PIC X.
           05  TREP-FILLER          PIC X(36).
