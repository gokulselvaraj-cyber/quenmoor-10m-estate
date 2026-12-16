<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-exclusion-list: emea marine exclusion before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Exclusion" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-exclusion">
  <h1>Emea Marine Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Currency code</th>
      <th>Reserve amount</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(emeaMarineExclusion.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaMarineExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-exclusion.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaMarineExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineExclusion.marineRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineExclusion.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaMarineExclusion.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(emeaMarineExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineExclusion.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineExclusion.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineExclusion.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineExclusion.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineExclusion.exclusionNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaMarineExclusion.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineExclusion.currencyCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineExclusion.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineExclusion.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-exclusion.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineExclusion.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineExclusion.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineExclusion.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineExclusion.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineExclusion.exclusionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaMarineExclusion.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaMarineExclusion.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-exclusion.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaMarineExclusion.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaMarineExclusion.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaMarineExclusion.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
