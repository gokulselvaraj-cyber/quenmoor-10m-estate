      * ==================================================================
      * COPYBOOK : CERP00UN - EMEA PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP00UN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(10).
           05  CERP-TREATY-REF            PIC X(12).
           05  CERP-APPROVED-FLAG         PIC X.
           05  CERP-SURVEYOR-REF          PIC X(12).
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-PRIORITY              PIC S9(9) COMP.
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-LINE-COUNT            PIC S9(9) COMP.
           05  CERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERP-BROKER-REF            PIC X(14).
           05  CERP-LIEN-FLAG             PIC X.
           05  CERP-FILLER          PIC X(39).
