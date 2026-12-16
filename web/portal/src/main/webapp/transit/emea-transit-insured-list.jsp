<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-insured-list: emea transit insured for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Insured" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-insured">
  <h1>Emea Transit Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Transit ref</th>
      <th>Gross amount</th>
      <th>Gross weight kg</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaTransitInsured.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-insured.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaTransitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitInsured.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaTransitInsured.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitInsured.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitInsured.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitInsured.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaTransitInsured.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaTransitInsured.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaTransitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaTransitInsured.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaTransitInsured.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitInsured.insuredNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.insuredNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitInsured.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaTransitInsured.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaTransitInsured.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaTransitInsured.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitInsured.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-insured.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaTransitInsured.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaTransitInsured.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitInsured.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(emeaTransitInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaTransitInsured.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
