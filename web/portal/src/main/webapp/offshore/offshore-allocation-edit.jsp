<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-allocation-edit: offshore allocation when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Allocation" />
</jsp:include>
<div class="qnm-page qnm-offshore-allocation">
  <h1>Offshore Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Offshore ref</th>
      <th>Remarks</th>
      <th>Lien flag</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreAllocation.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-allocation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAllocation.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAllocation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAllocation.portOfDischarge == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreAllocation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAllocation.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAllocation.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreAllocation.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreAllocation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAllocation.offshoreRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAllocation.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAllocation.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAllocation.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAllocation.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreAllocation.allocationNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAllocation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-allocation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAllocation.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreAllocation.offshoreRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAllocation.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAllocation.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-allocation.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(offshoreAllocation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${offshoreAllocation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-allocation.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
