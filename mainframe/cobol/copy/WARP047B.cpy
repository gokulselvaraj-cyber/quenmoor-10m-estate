      * ==================================================================
      * COPYBOOK : WARP047B - BALTIC PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP047B.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(16).
           05  WARP-VESSEL-NAME           PIC X(40).
           05  WARP-STATUS-CODE           PIC X(3).
           05  WARP-PORT-OF-LOADING       PIC X(5).
           05  WARP-QUANTITY              PIC S9(9) COMP.
           05  WARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARP-LINE-COUNT            PIC S9(9) COMP.
           05  WARP-CONTACT-EMAIL         PIC X(80).
           05  WARP-FILLER          PIC X(39).
