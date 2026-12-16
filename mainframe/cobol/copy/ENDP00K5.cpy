      * ==================================================================
      * COPYBOOK : ENDP00K5 - EMEA PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP00K5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(10).
           05  ENDP-PRIORITY              PIC S9(9) COMP.
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-VESSEL-NAME           PIC X(40).
           05  ENDP-QUANTITY              PIC S9(9) COMP.
           05  ENDP-CURRENCY-CODE         PIC X(3).
           05  ENDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDP-CONTACT-EMAIL         PIC X(80).
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-LIEN-FLAG             PIC X.
           05  ENDP-FILLER          PIC X(21).
