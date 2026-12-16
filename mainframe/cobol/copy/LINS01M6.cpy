      * ==================================================================
      * COPYBOOK : LINS01M6 - APAC STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS01M6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(16).
           05  LINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-VESSEL-NAME           PIC X(40).
           05  LINS-SURVEYOR-REF          PIC X(12).
           05  LINS-LIEN-FLAG             PIC X.
           05  LINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-PRIORITY              PIC S9(9) COMP.
           05  LINS-CONTACT-EMAIL         PIC X(80).
           05  LINS-APPROVED-FLAG         PIC X.
           05  LINS-FILLER          PIC X(22).
