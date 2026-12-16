<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-recovery-search: broker recovery when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Recovery" />
</jsp:include>
<div class="qnm-page qnm-broker-recovery">
  <h1>Broker Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Broker ref</th>
      <th>Rate pct</th>
      <th>Surveyor ref</th>
      <th>Effective date</th>
      <th>Port of loading</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerRecovery.recoveryNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRecovery.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRecovery.recoveryNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerRecovery.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerRecovery.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${brokerRecovery.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerRecovery.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerRecovery.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRecovery.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRecovery.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-recovery.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRecovery.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRecovery.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerRecovery.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRecovery.recoveryNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRecovery.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-recovery.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerRecovery.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRecovery.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerRecovery.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRecovery.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerRecovery.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerRecovery.recoveryNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRecovery.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-recovery.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRecovery.recoveryNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerRecovery.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerRecovery.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerRecovery.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRecovery.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
