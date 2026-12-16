      * ==================================================================
      * COPYBOOK : WARF05JN - EMEA1FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF05JN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(16).
           05  WARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARF-CONTACT-EMAIL         PIC X(80).
           05  WARF-PRIORITY              PIC S9(9) COMP.
           05  WARF-SURVEYOR-REF          PIC X(12).
           05  WARF-TREATY-REF            PIC X(12).
           05  WARF-CREATED-BY            PIC X(12).
           05  WARF-FILLER          PIC X(27).
