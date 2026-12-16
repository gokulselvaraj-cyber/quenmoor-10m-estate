<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-deductible-summary: storage deductible for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Deductible" />
</jsp:include>
<div class="qnm-page qnm-storage-deductible">
  <h1>Storage Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Storage ref</th>
      <th>Cargo class</th>
      <th>Updated ts</th>
      <th>Lien flag</th>
      <th>Reserve amount</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageDeductible.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-deductible.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-deductible.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-deductible.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDeductible.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDeductible.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-deductible.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageDeductible.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDeductible.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDeductible.deductibleNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(storageDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageDeductible.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-deductible.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDeductible.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageDeductible.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDeductible.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageDeductible.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageDeductible.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageDeductible.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-deductible.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageDeductible.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageDeductible.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-deductible.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(storageDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageDeductible.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageDeductible.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageDeductible.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${storageDeductible.deductibleNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageDeductible.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageDeductible.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageDeductible.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${storageDeductible.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-deductible.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
