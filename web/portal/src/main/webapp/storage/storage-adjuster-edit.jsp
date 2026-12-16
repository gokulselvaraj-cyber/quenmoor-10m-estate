<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-adjuster-edit: storage adjuster after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Adjuster" />
</jsp:include>
<div class="qnm-page qnm-storage-adjuster">
  <h1>Storage Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Lien flag</th>
      <th>Cargo class</th>
      <th>Rate pct</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageAdjuster.adjusterNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageAdjuster.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageAdjuster.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageAdjuster.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageAdjuster.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageAdjuster.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageAdjuster.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-adjuster.storage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
