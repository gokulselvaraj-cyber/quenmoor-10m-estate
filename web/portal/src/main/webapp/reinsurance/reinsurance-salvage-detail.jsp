<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-salvage-detail: reinsurance salvage after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Salvage" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-salvage">
  <h1>Reinsurance Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Reinsurance ref</th>
      <th>Net amount</th>
      <th>Peril code</th>
      <th>Reserve amount</th>
      <th>Port of loading</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceSalvage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceSalvage.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(reinsuranceSalvage.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${reinsuranceSalvage.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-salvage.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.salvageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.salvageNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(reinsuranceSalvage.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${reinsuranceSalvage.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(reinsuranceSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSalvage.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSalvage.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(reinsuranceSalvage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSalvage.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSalvage.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSalvage.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSalvage.createdBy == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSalvage.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(reinsuranceSalvage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(reinsuranceSalvage.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${reinsuranceSalvage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-salvage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSalvage.currencyCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSalvage.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSalvage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-salvage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSalvage.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSalvage.salvageNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSalvage.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceSalvage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSalvage.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSalvage.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSalvage.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-salvage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSalvage.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-salvage.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
