<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-audit-edit: broker audit when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Audit" />
</jsp:include>
<div class="qnm-page qnm-broker-audit">
  <h1>Broker Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Currency code</th>
      <th>Vessel name</th>
      <th>Sum insured</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAudit.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerAudit.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${brokerAudit.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAudit.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAudit.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(brokerAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAudit.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerAudit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerAudit.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-audit.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAudit.surveyorRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAudit.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAudit.vesselName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAudit.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(brokerAudit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAudit.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(brokerAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${brokerAudit.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerAudit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${brokerAudit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-audit.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerAudit.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerAudit.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-audit.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAudit.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerAudit.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerAudit.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerAudit.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAudit.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAudit.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAudit.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
