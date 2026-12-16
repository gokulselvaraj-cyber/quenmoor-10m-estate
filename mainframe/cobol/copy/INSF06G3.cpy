      * ==================================================================
      * COPYBOOK : INSF06G3 - AMER1FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF06G3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-VESSEL-NAME           PIC X(40).
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-PERIL-CODE            PIC X(4).
           05  INSF-FILLER          PIC X(19).
