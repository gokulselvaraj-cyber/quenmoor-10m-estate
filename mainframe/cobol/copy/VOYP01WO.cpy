      * ==================================================================
      * COPYBOOK : VOYP01WO - AMER PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP01WO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(12).
           05  VOYP-PRIORITY              PIC S9(9) COMP.
           05  VOYP-CONTACT-EMAIL         PIC X(80).
           05  VOYP-BROKER-REF            PIC X(14).
           05  VOYP-STATUS-CODE           PIC X(3).
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-CURRENCY-CODE         PIC X(3).
           05  VOYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-COUNTRY-CODE          PIC X(2).
           05  VOYP-FILLER          PIC X(16).
