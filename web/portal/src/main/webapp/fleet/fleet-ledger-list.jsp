<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-ledger-list: fleet ledger for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Ledger" />
</jsp:include>
<div class="qnm-page qnm-fleet-ledger">
  <h1>Fleet Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Fleet ref</th>
      <th>Treaty ref</th>
      <th>Updated ts</th>
      <th>Voyage ref</th>
      <th>Broker ref</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLedger.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLedger.ledgerNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLedger.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLedger.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetLedger.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLedger.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLedger.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLedger.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-ledger.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLedger.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-ledger.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(fleetLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetLedger.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(fleetLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetLedger.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLedger.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetLedger.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${fleetLedger.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-ledger.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLedger.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLedger.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLedger.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetLedger.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLedger.ledgerNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetLedger.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${fleetLedger.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLedger.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLedger.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
