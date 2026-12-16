<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-deductible-search: reinsurance deductible ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Deductible" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-deductible">
  <h1>Reinsurance Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Reinsurance ref</th>
      <th>Peril code</th>
      <th>Container count</th>
      <th>Deductible amount</th>
      <th>Country code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceDeductible.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(reinsuranceDeductible.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceDeductible.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceDeductible.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(reinsuranceDeductible.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceDeductible.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDeductible.vesselName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDeductible.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDeductible.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDeductible.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-deductible.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDeductible.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-deductible.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(reinsuranceDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDeductible.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceDeductible.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDeductible.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDeductible.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-deductible.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDeductible.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceDeductible.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceDeductible.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.deductibleNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceDeductible.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceDeductible.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
