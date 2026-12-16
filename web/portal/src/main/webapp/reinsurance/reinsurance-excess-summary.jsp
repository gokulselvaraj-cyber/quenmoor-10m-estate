<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-excess-summary: reinsurance excess for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Excess" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-excess">
  <h1>Reinsurance Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Reinsurance ref</th>
      <th>Created ts</th>
      <th>Remarks</th>
      <th>Tax amount</th>
      <th>Net amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceExcess.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-excess.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(reinsuranceExcess.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceExcess.expiryDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceExcess.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceExcess.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-excess.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(reinsuranceExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceExcess.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceExcess.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(reinsuranceExcess.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${reinsuranceExcess.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-excess.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceExcess.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-excess.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceExcess.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceExcess.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceExcess.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-excess.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceExcess.excessNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-excess.excess-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceExcess.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceExcess.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-excess.priority.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceExcess.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-excess.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceExcess.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-excess.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
