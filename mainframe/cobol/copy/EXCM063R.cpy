      * ==================================================================
      * COPYBOOK : EXCM063R - APAC1MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM063R.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-QUANTITY              PIC S9(9) COMP.
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-FILLER          PIC X(31).
