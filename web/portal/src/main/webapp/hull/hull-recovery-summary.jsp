<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-recovery-summary: hull recovery once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullRecovery.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullRecovery.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-recovery.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullRecovery.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRecovery.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRecovery.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(hullRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRecovery.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRecovery.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
