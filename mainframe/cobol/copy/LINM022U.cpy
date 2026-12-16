      * ==================================================================
      * COPYBOOK : LINM022U - AMER MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM022U.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(16).
           05  LINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-PORT-OF-LOADING       PIC X(5).
           05  LINM-CONTACT-EMAIL         PIC X(80).
           05  LINM-REMARKS               PIC X(120).
           05  LINM-COUNTRY-CODE          PIC X(2).
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-STATUS-CODE           PIC X(3).
           05  LINM-PORT-OF-DISCHARGE     PIC X(5).
           05  LINM-FILLER          PIC X(22).
