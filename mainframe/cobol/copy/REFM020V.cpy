      * ==================================================================
      * COPYBOOK : REFM020V - AMER MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM020V.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(12).
           05  REFM-PRIORITY              PIC S9(9) COMP.
           05  REFM-STATUS-CODE           PIC X(3).
           05  REFM-PORT-OF-LOADING       PIC X(5).
           05  REFM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-TREATY-REF            PIC X(12).
           05  REFM-PERIL-CODE            PIC X(4).
           05  REFM-REMARKS               PIC X(120).
           05  REFM-FILLER          PIC X(23).
