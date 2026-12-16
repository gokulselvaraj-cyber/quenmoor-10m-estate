<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-adjuster-list: emea cargo adjuster when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Adjuster" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-adjuster">
  <h1>Emea Cargo Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Cargo ref</th>
      <th>Gross amount</th>
      <th>Port of loading</th>
      <th>Approved flag</th>
      <th>Currency code</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaCargoAdjuster.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaCargoAdjuster.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoAdjuster.currencyCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoAdjuster.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoAdjuster.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-adjuster.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoAdjuster.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-adjuster.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaCargoAdjuster.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoAdjuster.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoAdjuster.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoAdjuster.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoAdjuster.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoAdjuster.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoAdjuster.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoAdjuster.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoAdjuster.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
