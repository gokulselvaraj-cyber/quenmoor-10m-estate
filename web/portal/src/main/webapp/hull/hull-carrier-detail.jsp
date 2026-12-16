<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-carrier-detail: hull carrier after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Carrier" />
</jsp:include>
<div class="qnm-page qnm-hull-carrier">
  <h1>Hull Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Hull ref</th>
      <th>Created by</th>
      <th>Peril code</th>
      <th>Gross amount</th>
      <th>Line count</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullCarrier.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCarrier.grossAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCarrier.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCarrier.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullCarrier.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${hullCarrier.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-carrier.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullCarrier.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-carrier.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCarrier.carrierNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.carrierNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCarrier.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCarrier.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-carrier.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCarrier.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCarrier.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCarrier.carrierNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullCarrier.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullCarrier.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCarrier.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCarrier.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCarrier.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-carrier.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-carrier.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullCarrier.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-carrier.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullCarrier.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullCarrier.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullCarrier.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullCarrier.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
