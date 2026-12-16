<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-renewal-edit: liability renewal for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Renewal" />
</jsp:include>
<div class="qnm-page qnm-liability-renewal">
  <h1>Liability Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Liability ref</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Container count</th>
      <th>Priority</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityRenewal.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-renewal.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityRenewal.liabilityRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityRenewal.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityRenewal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityRenewal.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityRenewal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityRenewal.renewalNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-renewal.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityRenewal.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityRenewal.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-renewal.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityRenewal.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${liabilityRenewal.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-renewal.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRenewal.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRenewal.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-renewal.rate-pct.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
