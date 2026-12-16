<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-accumulation-detail: storage accumulation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Accumulation" />
</jsp:include>
<div class="qnm-page qnm-storage-accumulation">
  <h1>Storage Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Storage ref</th>
      <th>Insured name</th>
      <th>Rate pct</th>
      <th>Gross weight kg</th>
      <th>Gross amount</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAccumulation.accumulationNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAccumulation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageAccumulation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${storageAccumulation.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAccumulation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAccumulation.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-accumulation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-accumulation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-accumulation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${storageAccumulation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-accumulation.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageAccumulation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${storageAccumulation.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAccumulation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageAccumulation.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-accumulation.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageAccumulation.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageAccumulation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(storageAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageAccumulation.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
