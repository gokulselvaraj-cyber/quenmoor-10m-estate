<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-insured-edit: offshore insured ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Insured" />
</jsp:include>
<div class="qnm-page qnm-offshore-insured">
  <h1>Offshore Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Container count</th>
      <th>Contact email</th>
      <th>Reserve amount</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreInsured.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-insured.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-insured.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-insured.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-insured.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-insured.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(offshoreInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInsured.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(offshoreInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:if test="${offshoreInsured.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreInsured.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInsured.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreInsured.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInsured.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-insured.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-insured.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(offshoreInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInsured.insuredNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInsured.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-insured.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreInsured.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInsured.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInsured.offshoreRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInsured.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
