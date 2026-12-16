<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-depot-list: inland depot for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Depot" />
</jsp:include>
<div class="qnm-page qnm-inland-depot">
  <h1>Inland Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Inland ref</th>
      <th>Gross weight kg</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Tax amount</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandDepot.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDepot.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandDepot.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandDepot.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDepot.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandDepot.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-depot.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandDepot.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandDepot.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandDepot.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandDepot.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandDepot.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandDepot.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-depot.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandDepot.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandDepot.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandDepot.depotNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandDepot.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandDepot.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandDepot.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandDepot.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandDepot.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandDepot.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandDepot.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandDepot.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandDepot.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandDepot.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-depot.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandDepot.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${inlandDepot.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-depot.tax-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
