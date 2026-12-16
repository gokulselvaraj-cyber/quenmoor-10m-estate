      * ==================================================================
      * COPYBOOK : INSP02US - IBERIA PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP02US.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-FILLER          PIC X(20).
