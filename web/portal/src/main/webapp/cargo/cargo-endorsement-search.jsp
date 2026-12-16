<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-endorsement-search: cargo endorsement once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${cargoEndorsement.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(cargoEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoEndorsement.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoEndorsement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoEndorsement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoEndorsement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoEndorsement.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${cargoEndorsement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.endorsementNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoEndorsement.cargoRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoEndorsement.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(cargoEndorsement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${cargoEndorsement.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
