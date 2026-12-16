      * ==================================================================
      * COPYBOOK : RECP04VK - LEVANT PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP04VK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-CREATED-TS            PIC X(26).
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-PORT-OF-LOADING       PIC X(5).
           05  RECP-FILLER          PIC X(24).
