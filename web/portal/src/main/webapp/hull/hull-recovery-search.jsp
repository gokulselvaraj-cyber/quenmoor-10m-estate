<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-recovery-search: hull recovery for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Recovery" />
</jsp:include>
<div class="qnm-page qnm-hull-recovery">
  <h1>Hull Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Hull ref</th>
      <th>Status code</th>
      <th>Peril code</th>
      <th>Rate pct</th>
      <th>Country code</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullRecovery.hullRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(hullRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullRecovery.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullRecovery.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.recoveryNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullRecovery.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullRecovery.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullRecovery.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullRecovery.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(hullRecovery.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRecovery.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullRecovery.ratePct == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${hullRecovery.recoveryNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${hullRecovery.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullRecovery.perilCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.recoveryNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.recoveryNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.hullRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.hullRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
