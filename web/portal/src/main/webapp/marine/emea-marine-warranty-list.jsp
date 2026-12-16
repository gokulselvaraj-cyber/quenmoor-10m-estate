<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-warranty-list: emea marine warranty once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Warranty" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-warranty">
  <h1>Emea Marine Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Marine ref</th>
      <th>Created ts</th>
      <th>Tax amount</th>
      <th>Effective date</th>
      <th>Quantity</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineWarranty.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineWarranty.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(emeaMarineWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineWarranty.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineWarranty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineWarranty.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-warranty.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineWarranty.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineWarranty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineWarranty.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-warranty.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaMarineWarranty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaMarineWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaMarineWarranty.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-warranty.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaMarineWarranty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaMarineWarranty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${emeaMarineWarranty.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineWarranty.marineRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineWarranty.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineWarranty.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineWarranty.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineWarranty.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(emeaMarineWarranty.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${emeaMarineWarranty.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaMarineWarranty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
