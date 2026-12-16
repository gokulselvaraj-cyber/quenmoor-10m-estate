<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-warranty-list: inland warranty for the claims handler queue --%>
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
  <c:choose>
    <c:when test="${inlandWarranty.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandWarranty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandWarranty.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${inlandWarranty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.warrantyNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandWarranty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandWarranty.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-warranty.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.warrantyNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandWarranty.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-warranty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandWarranty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandWarranty.warrantyNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandWarranty.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandWarranty.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandWarranty.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-warranty.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandWarranty.grossAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandWarranty.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
