<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-warranty-detail: transit warranty once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Warranty" />
</jsp:include>
<div class="qnm-page qnm-transit-warranty">
  <h1>Transit Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Transit ref</th>
      <th>Tax amount</th>
      <th>Quantity</th>
      <th>Port of discharge</th>
      <th>Sum insured</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(transitWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${transitWarranty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-warranty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitWarranty.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-warranty.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${transitWarranty.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-warranty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(transitWarranty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${transitWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitWarranty.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitWarranty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitWarranty.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitWarranty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(transitWarranty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${transitWarranty.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitWarranty.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitWarranty.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(transitWarranty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitWarranty.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitWarranty.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitWarranty.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-warranty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitWarranty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitWarranty.transitRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitWarranty.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitWarranty.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-warranty.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitWarranty.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitWarranty.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-warranty.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitWarranty.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitWarranty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(transitWarranty.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
