<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-endorsement-detail: cargo endorsement when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Endorsement" />
</jsp:include>
<div class="qnm-page qnm-cargo-endorsement">
  <h1>Cargo Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Cargo ref</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Priority</th>
      <th>Cancelled flag</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoEndorsement.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoEndorsement.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoEndorsement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${cargoEndorsement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.cargoRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoEndorsement.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
