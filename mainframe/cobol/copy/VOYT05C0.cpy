      * ==================================================================
      * COPYBOOK : VOYT05C0 - EMEA1TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT05C0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(10).
           05  VOYT-REMARKS               PIC X(120).
           05  VOYT-COUNTRY-CODE          PIC X(2).
           05  VOYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYT-PORT-OF-LOADING       PIC X(5).
           05  VOYT-BROKER-REF            PIC X(14).
           05  VOYT-PRIORITY              PIC S9(9) COMP.
           05  VOYT-FILLER          PIC X(16).
