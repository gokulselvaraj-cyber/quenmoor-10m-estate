<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-warranty-edit: inland warranty before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Warranty" />
</jsp:include>
<div class="qnm-page qnm-inland-warranty">
  <h1>Inland Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Inland ref</th>
      <th>Gross weight kg</th>
      <th>Peril code</th>
      <th>Line count</th>
      <th>Tax amount</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandWarranty.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${inlandWarranty.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-warranty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandWarranty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandWarranty.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(inlandWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandWarranty.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandWarranty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
