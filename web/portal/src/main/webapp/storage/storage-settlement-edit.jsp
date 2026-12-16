<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-settlement-edit: storage settlement for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Settlement" />
</jsp:include>
<div class="qnm-page qnm-storage-settlement">
  <h1>Storage Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Insured name</th>
      <th>Vessel name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageSettlement.storageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageSettlement.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSettlement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(storageSettlement.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageSettlement.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${storageSettlement.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(storageSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storageSettlement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageSettlement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageSettlement.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSettlement.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageSettlement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageSettlement.settlementNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.settlement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageSettlement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageSettlement.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageSettlement.insuredName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageSettlement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageSettlement.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSettlement.deductibleAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageSettlement.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-settlement.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageSettlement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageSettlement.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageSettlement.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-settlement.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageSettlement.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-settlement.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageSettlement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storageSettlement.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageSettlement.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageSettlement.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageSettlement.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(storageSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
