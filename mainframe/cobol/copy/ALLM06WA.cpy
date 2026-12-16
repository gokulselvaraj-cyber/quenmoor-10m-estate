      * ==================================================================
      * COPYBOOK : ALLM06WA - NORDIC1MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM06WA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(12).
           05  ALLM-APPROVED-FLAG         PIC X.
           05  ALLM-TREATY-REF            PIC X(12).
           05  ALLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-BROKER-REF            PIC X(14).
           05  ALLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLM-INSURED-NAME          PIC X(60).
           05  ALLM-STATUS-CODE           PIC X(3).
           05  ALLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLM-LIEN-FLAG             PIC X.
           05  ALLM-PRIORITY              PIC S9(9) COMP.
           05  ALLM-FILLER          PIC X(26).
