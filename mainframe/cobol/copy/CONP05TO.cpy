      * ==================================================================
      * COPYBOOK : CONP05TO - APAC1PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP05TO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(16).
           05  CONP-REMARKS               PIC X(120).
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-CONTACT-EMAIL         PIC X(80).
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-APPROVED-FLAG         PIC X.
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(28).
