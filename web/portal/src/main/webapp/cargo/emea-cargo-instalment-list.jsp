<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-instalment-list: emea cargo instalment for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Instalment" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-instalment">
  <h1>Emea Cargo Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Cargo ref</th>
      <th>Lien flag</th>
      <th>Treaty ref</th>
      <th>Net amount</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaCargoInstalment.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaCargoInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaCargoInstalment.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-instalment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoInstalment.netAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoInstalment.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoInstalment.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-instalment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoInstalment.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-instalment.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoInstalment.instalmentNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoInstalment.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-instalment.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoInstalment.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-instalment.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaCargoInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaCargoInstalment.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-instalment.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
